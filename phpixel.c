/* phppixel extension for PHP (c) 2025 Project Saturn Studios */

#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"
#include "zend_exceptions.h"
#include "php_phpixel.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>

/* For compatibility with older PHP versions */
#ifndef ZEND_PARSE_PARAMETERS_NONE
#define ZEND_PARSE_PARAMETERS_NONE() \
	ZEND_PARSE_PARAMETERS_START(0, 0) \
	ZEND_PARSE_PARAMETERS_END()
#endif

/* SPI Constants */
#define SPI_SPEED_HZ 6400000  /* 6.4 MHz for WS281x timing */

/* Forward declarations for PHP methods */
PHP_METHOD(NeoPixel, __construct);
PHP_METHOD(NeoPixel, begin);
PHP_METHOD(NeoPixel, updateLength);
PHP_METHOD(NeoPixel, updateType);
PHP_METHOD(NeoPixel, setPixelColor);
PHP_METHOD(NeoPixel, fill);
PHP_METHOD(NeoPixel, getPixelColor);
PHP_METHOD(NeoPixel, setBrightness);
PHP_METHOD(NeoPixel, getBrightness);
PHP_METHOD(NeoPixel, clear);
PHP_METHOD(NeoPixel, show);
PHP_METHOD(NeoPixel, getPixelCount);
PHP_METHOD(NeoPixel, getDevicePath);
PHP_METHOD(NeoPixel, getPixelType);
PHP_METHOD(NeoPixel, setDevicePath);

/* Forward declarations for SPI helper functions */
static int spi_open(const char* device);
static void spi_close(int fd);
static int spi_write(int fd, unsigned char* data, int len);
static void encode_ws2812_byte(unsigned char byte, unsigned char* output);

/* Include arginfo after method declarations */
#include "phpixel_arginfo.h"

/* ===== NeoPixel Class Implementation ===== */

/* Class entry pointers - will be set during MINIT */
zend_class_entry *neopixel_ce;
zend_class_entry *microcontroller_exception_ce;

/* Object handlers - custom handlers for our class */
static zend_object_handlers neopixel_object_handlers;

/* The C struct that holds our actual data */
typedef struct _neopixel_data {
	uint16_t numLEDs;    /* Number of pixels in the strip */
	uint16_t numBytes;   /* Size of 'pixels' buffer */
	char *devicePath;    /* SPI device path (e.g., "/dev/spidev1.0") */
	char *pixelType;     /* Pixel type string (e.g., "GRB", "RGB", "GRBW") */
	int spi_fd;          /* SPI file descriptor (-1 if not open) */
	bool begun;          /* Has begin() been called? */
	uint8_t brightness;  /* Global brightness 0-255 */
	uint8_t *pixels;     /* Pixel data buffer (RGB or RGBW per pixel) */
	uint8_t rOffset;     /* Red index within each 3- or 4-byte pixel */
	uint8_t gOffset;     /* Index of green byte */
	uint8_t bOffset;     /* Index of blue byte */
	uint8_t wOffset;     /* Index of white (==rOffset if no white) */
	uint32_t endTime;    /* Latch timing reference (microseconds) */
} neopixel_data;

/* PHP object wrapper - combines our data with PHP's object header */
typedef struct _neopixel_object {
	neopixel_data *data;  /* Pointer to our C data */
	zend_object std;      /* PHP object header - MUST be last */
} neopixel_object;

/* Macro to get our object from a zval */
#define Z_NEOPIXEL_P(zv) neopixel_fetch_object(Z_OBJ_P(zv))

/* Helper function to fetch our object from a zend_object */
static inline neopixel_object *neopixel_fetch_object(zend_object *obj)
{
	return (neopixel_object *)((char *)obj - XtOffsetOf(neopixel_object, std));
}

/* Forward declaration for pixel type parsing functions */
static int parse_pixel_type(const char* type, uint8_t* r, uint8_t* g, uint8_t* b, uint8_t* w);
static void update_type(neopixel_data* data, const char* type);

/* Create handler - called when "new NeoPixel()" is executed */
static zend_object *neopixel_create_object(zend_class_entry *ce)
{
	neopixel_object *intern;
	
	/* Allocate memory for our object wrapper */
	intern = zend_object_alloc(sizeof(neopixel_object), ce);
	
	/* Initialize the PHP object part */
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	
	/* Allocate memory for our C data structure */
	intern->data = emalloc(sizeof(neopixel_data));
	
	/* Initialize with default values */
	intern->data->numLEDs = 0;        /* Will be set in __construct */
	intern->data->numBytes = 0;       /* Will be set in updateLength() */
	intern->data->devicePath = NULL;  /* Will be set in __construct */
	intern->data->pixelType = NULL;   /* Will be set in __construct */
	intern->data->spi_fd = -1;        /* Not opened yet */
	intern->data->begun = false;      /* Not initialized yet */
	intern->data->brightness = 255;   /* Default brightness 255 (full) */
	intern->data->pixels = NULL;      /* No buffer allocated yet */
	intern->data->rOffset = 1;        /* Default RGB order (GRB) */
	intern->data->gOffset = 0;        /* G=0, R=1, B=2 */
	intern->data->bOffset = 2;
	intern->data->wOffset = 1;        /* Same as rOffset for RGB (no white) */
	intern->data->endTime = 0;        /* No timing reference yet */
	
	/* Set up our custom object handlers */
	intern->std.handlers = &neopixel_object_handlers;
	
	return &intern->std;
}

/* Free handler - called when the object is destroyed */
static void neopixel_free_object(zend_object *object)
{
	neopixel_object *intern = neopixel_fetch_object(object);
	
	/* Free our C data structure */
	if (intern->data) {
		/* Close the SPI device if it's open */
		if (intern->data->spi_fd >= 0) {
			spi_close(intern->data->spi_fd);
			intern->data->spi_fd = -1;
		}
		
		/* Free the device path string if it was allocated */
		if (intern->data->devicePath) {
			efree(intern->data->devicePath);
			intern->data->devicePath = NULL;
		}
		
		/* Free the pixel type string if it was allocated */
		if (intern->data->pixelType) {
			efree(intern->data->pixelType);
			intern->data->pixelType = NULL;
		}
		
		/* Free the pixel buffer if it was allocated */
		if (intern->data->pixels) {
			efree(intern->data->pixels);
			intern->data->pixels = NULL;
		}
		
		/* Free the data structure itself */
		efree(intern->data);
		intern->data = NULL;
	}
	
	/* Free the standard object properties */
	zend_object_std_dtor(&intern->std);
}

/* ===== NeoPixel Methods ===== */

/* Constructor: new NeoPixel($numPixels, $devicePath, $type) */
PHP_METHOD(NeoPixel, __construct)
{
	zend_long num_pixels;
	char *device_path;
	size_t device_path_len;
	char *pixel_type;
	size_t pixel_type_len;
	
	/* Parse constructor parameters */
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(num_pixels)
		Z_PARAM_STRING(device_path, device_path_len)
		Z_PARAM_STRING(pixel_type, pixel_type_len)
	ZEND_PARSE_PARAMETERS_END();
	
	/* Validate the parameters */
	if (num_pixels <= 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Number of pixels must be greater than 0", 0);
		RETURN_THROWS();
	}
	
	if (device_path_len == 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Device path cannot be empty", 0);
		RETURN_THROWS();
	}
	
	if (pixel_type_len == 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Pixel type cannot be empty", 0);
		RETURN_THROWS();
	}
	
	/* Validate pixel type format */
	uint8_t r, g, b, w;
	if (!parse_pixel_type(pixel_type, &r, &g, &b, &w)) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Invalid pixel type. Must be 3 or 4 characters (RGB, GRB, RGBW, etc.)", 0);
		RETURN_THROWS();
	}
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Store the number of LEDs first (needed by update_type) */
	intern->data->numLEDs = (uint16_t)num_pixels;
	
	/* Call update_type to set color offsets BEFORE allocating pixel buffer */
	update_type(intern->data, pixel_type);
	
	/* Now allocate the pixel buffer with the correct byte count */
	/* Free existing data (if any) - though there shouldn't be any in constructor */
	if (intern->data->pixels) {
		efree(intern->data->pixels);
		intern->data->pixels = NULL;
	}
	
	/* Allocate pixel buffer based on pixel type (RGB=3 bytes, RGBW=4 bytes) */
	intern->data->numBytes = num_pixels * ((intern->data->wOffset == intern->data->rOffset) ? 3 : 4);
	intern->data->pixels = (uint8_t *)emalloc(intern->data->numBytes);
	
	if (intern->data->pixels) {
		memset(intern->data->pixels, 0, intern->data->numBytes);
	} else {
		/* Allocation failed */
		intern->data->numLEDs = 0;
		intern->data->numBytes = 0;
		zend_throw_exception(microcontroller_exception_ce, 
			"Failed to allocate pixel buffer", 0);
		RETURN_THROWS();
	}
	
	/* Store the device path (allocate and copy) */
	intern->data->devicePath = estrdup(device_path);
	
	/* Store the pixel type (allocate and copy) */
	intern->data->pixelType = estrdup(pixel_type);
}

/* Method: begin() - Initialize the strip (open SPI device) */
PHP_METHOD(NeoPixel, begin)
{
	/* No parameters expected */
	ZEND_PARSE_PARAMETERS_NONE();
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Check if device path is set */
	if (!intern->data->devicePath || strlen(intern->data->devicePath) == 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Device path not set. Cannot begin.", 0);
		RETURN_THROWS();
	}
	
	/* If already begun and SPI is open, close it first */
	if (intern->data->begun && intern->data->spi_fd >= 0) {
		spi_close(intern->data->spi_fd);
		intern->data->spi_fd = -1;
	}
	
	/* Open the SPI device */
	intern->data->spi_fd = spi_open(intern->data->devicePath);
	if (intern->data->spi_fd < 0) {
		intern->data->begun = false;
		zend_throw_exception(microcontroller_exception_ce, 
			"Failed to open SPI device. Check device path and permissions.", 0);
		RETURN_THROWS();
	}
	
	/* Mark as begun */
	intern->data->begun = true;
	
	/* Clear the LEDs (set all pixels to 0) */
	if (intern->data->pixels && intern->data->numBytes > 0) {
		memset(intern->data->pixels, 0, intern->data->numBytes);
	}
}

/* Method: updateLength() - Allocate/reallocate pixel buffer */
PHP_METHOD(NeoPixel, updateLength)
{
	zend_long n;
	
	/* Parse parameters */
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	
	/* Validate parameter */
	if (n <= 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Number of pixels must be greater than 0", 0);
		RETURN_THROWS();
	}
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Free existing data (if any) */
	if (intern->data->pixels) {
		efree(intern->data->pixels);
		intern->data->pixels = NULL;
	}
	
	/* Allocate new data -- note: ALL PIXELS ARE CLEARED */
	/* Calculate size: 3 bytes for RGB, 4 bytes for RGBW */
	intern->data->numBytes = n * ((intern->data->wOffset == intern->data->rOffset) ? 3 : 4);
	
	/* Allocate and zero the buffer */
	intern->data->pixels = (uint8_t *)emalloc(intern->data->numBytes);
	if (intern->data->pixels) {
		memset(intern->data->pixels, 0, intern->data->numBytes);
		intern->data->numLEDs = (uint16_t)n;
	} else {
		/* Allocation failed */
		intern->data->numLEDs = 0;
		intern->data->numBytes = 0;
		zend_throw_exception(microcontroller_exception_ce, 
			"Failed to allocate pixel buffer", 0);
		RETURN_THROWS();
	}
}

/* Method: updateType() - Change pixel type (color order) */
PHP_METHOD(NeoPixel, updateType)
{
	char *pixel_type;
	size_t pixel_type_len;
	
	/* Parse parameters */
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STRING(pixel_type, pixel_type_len)
	ZEND_PARSE_PARAMETERS_END();
	
	/* Validate parameter */
	if (pixel_type_len == 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Pixel type cannot be empty", 0);
		RETURN_THROWS();
	}
	
	/* Validate pixel type format */
	uint8_t r, g, b, w;
	if (!parse_pixel_type(pixel_type, &r, &g, &b, &w)) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Invalid pixel type. Must be 3 or 4 characters (RGB, GRB, RGBW, etc.)", 0);
		RETURN_THROWS();
	}
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Call the internal update_type function */
	update_type(intern->data, pixel_type);
	
	/* Update the stored pixel type string */
	if (intern->data->pixelType) {
		efree(intern->data->pixelType);
	}
	intern->data->pixelType = estrdup(pixel_type);
}

/* Method: getPixelCount() */
PHP_METHOD(NeoPixel, getPixelCount)
{
	/* No parameters expected */
	ZEND_PARSE_PARAMETERS_NONE();
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Return the stored value */
	RETURN_LONG(intern->data->numLEDs);
}

/* Method: getDevicePath() - Get the SPI device path */
PHP_METHOD(NeoPixel, getDevicePath)
{
	/* No parameters expected */
	ZEND_PARSE_PARAMETERS_NONE();
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Return the stored device path */
	if (intern->data->devicePath) {
		RETURN_STRING(intern->data->devicePath);
	} else {
		RETURN_EMPTY_STRING();
	}
}

/* Method: getPixelType() - Get the pixel type string */
PHP_METHOD(NeoPixel, getPixelType)
{
	/* No parameters expected */
	ZEND_PARSE_PARAMETERS_NONE();

	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Return the stored pixel type */
	if (intern->data->pixelType) {
		RETURN_STRING(intern->data->pixelType);
	} else {
		RETURN_EMPTY_STRING();
	}
}

/* Method: setDevicePath() - Set the SPI device path */
PHP_METHOD(NeoPixel, setDevicePath)
{
	char *device_path;
	size_t device_path_len;
	
	/* Parse method parameters */
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STRING(device_path, device_path_len)
	ZEND_PARSE_PARAMETERS_END();
	
	/* Validate the parameter */
	if (device_path_len == 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Device path cannot be empty", 0);
		RETURN_THROWS();
	}
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* If begun and SPI is open, close the old SPI device */
	if (intern->data->begun && intern->data->spi_fd >= 0) {
		spi_close(intern->data->spi_fd);
		intern->data->spi_fd = -1;
	}
	
	/* Free the old device path if it exists */
	if (intern->data->devicePath) {
		efree(intern->data->devicePath);
		intern->data->devicePath = NULL;
	}
	
	/* Store the new device path */
	intern->data->devicePath = estrdup(device_path);
	
	/* If begun, reopen the SPI device with the new path */
	if (intern->data->begun) {
		intern->data->spi_fd = spi_open(intern->data->devicePath);
		if (intern->data->spi_fd < 0) {
			zend_throw_exception(microcontroller_exception_ce, 
				"Failed to open SPI device", 0);
			RETURN_THROWS();
		}
	}
}

/* Method: setPixelColor() - Set individual pixel color */
PHP_METHOD(NeoPixel, setPixelColor)
{
	zend_long n, r, g, b, w = 0;
	
	/* Parse parameters - w is optional with default 0 */
	ZEND_PARSE_PARAMETERS_START(4, 5)
		Z_PARAM_LONG(n)
		Z_PARAM_LONG(r)
		Z_PARAM_LONG(g)
		Z_PARAM_LONG(b)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(w)
	ZEND_PARSE_PARAMETERS_END();

	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Validate pixel index */
	if (n < 0 || n >= intern->data->numLEDs) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Pixel index out of range", 0);
		RETURN_THROWS();
	}
	
	/* Clamp color values to 0-255 */
	r = (r < 0) ? 0 : (r > 255) ? 255 : r;
	g = (g < 0) ? 0 : (g > 255) ? 255 : g;
	b = (b < 0) ? 0 : (b > 255) ? 255 : b;
	w = (w < 0) ? 0 : (w > 255) ? 255 : w;
	
	/* Check if pixel buffer is allocated */
	if (!intern->data->pixels) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Pixel buffer not allocated", 0);
		RETURN_THROWS();
	}
	
	/* Calculate the starting position for this pixel */
	uint8_t *p = &intern->data->pixels[n * ((intern->data->wOffset == intern->data->rOffset) ? 3 : 4)];
	
	/* Set the pixel color using the offset mappings */
	p[intern->data->rOffset] = (uint8_t)r;
	p[intern->data->gOffset] = (uint8_t)g;
	p[intern->data->bOffset] = (uint8_t)b;
	
	/* Set white channel if RGBW */
	if (intern->data->wOffset != intern->data->rOffset) {
		p[intern->data->wOffset] = (uint8_t)w;
	}
}

/* Method: clear() - Clear all pixels (set to 0) */
PHP_METHOD(NeoPixel, clear)
{
	/* No parameters expected */
	ZEND_PARSE_PARAMETERS_NONE();

	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Clear the pixel buffer if it exists */
	if (intern->data->pixels && intern->data->numBytes > 0) {
		memset(intern->data->pixels, 0, intern->data->numBytes);
	}
}

/* Method: show() - Send pixel data to LEDs via SPI */
PHP_METHOD(NeoPixel, show)
{
	/* No parameters expected */
	ZEND_PARSE_PARAMETERS_NONE();
	
	/* Get our object */
	neopixel_object *intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Check if begun */
	if (!intern->data->begun || intern->data->spi_fd < 0) {
		zend_throw_exception(microcontroller_exception_ce, 
			"SPI device not initialized. Call begin() first.", 0);
		RETURN_THROWS();
	}
	
	/* Check if pixel buffer exists */
	if (!intern->data->pixels) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Pixel buffer not allocated", 0);
		RETURN_THROWS();
	}
	
	/* Calculate encoded buffer size: 3 colors * 8 bits * led_count + 100 bytes reset */
	int encoded_size = (intern->data->numLEDs * 3 * 8) + 100;
	unsigned char* encoded_buffer = (unsigned char*)emalloc(encoded_size);
	if (!encoded_buffer) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Failed to allocate encoded buffer", 0);
		RETURN_THROWS();
	}
	
	int pos = 0;
	
	/* Encode each LED - WS2812 uses GRB order at hardware level */
	for (int i = 0; i < intern->data->numLEDs; i++) {
		/* Get pixel data based on bytes per pixel (3 for RGB, 4 for RGBW) */
		int bytes_per_pixel = (intern->data->wOffset == intern->data->rOffset) ? 3 : 4;
		uint8_t *p = &intern->data->pixels[i * bytes_per_pixel];
		
		/* Extract color values using offsets */
		uint8_t r = p[intern->data->rOffset];
		uint8_t g = p[intern->data->gOffset];
		uint8_t b = p[intern->data->bOffset];
		
		/* Apply brightness scaling if set (0 = off, 255 = full) */
		if (intern->data->brightness > 0 && intern->data->brightness < 255) {
			r = (r * intern->data->brightness) / 255;
			g = (g * intern->data->brightness) / 255;
			b = (b * intern->data->brightness) / 255;
		} else if (intern->data->brightness == 0) {
			r = g = b = 0; /* Full off */
		}
		
		/* WS2812 hardware order is GRB */
		encode_ws2812_byte(g, &encoded_buffer[pos]); pos += 8;
		encode_ws2812_byte(r, &encoded_buffer[pos]); pos += 8;
		encode_ws2812_byte(b, &encoded_buffer[pos]); pos += 8;
	}
	
	/* Add reset signal (50+ microseconds of low = ~100 bytes at 6.4MHz) */
	for (int i = 0; i < 100; i++) {
		encoded_buffer[pos++] = 0x00;
	}
	
	/* Write to SPI */
	int success = spi_write(intern->data->spi_fd, encoded_buffer, pos);
	
	/* Free the encoded buffer */
	efree(encoded_buffer);
	
	/* Check write result */
	if (!success) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Failed to write to SPI device", 0);
		RETURN_THROWS();
	}
	
	/* Small delay to ensure data is transmitted */
	usleep(1000);
}

/**
 * fill() - Fill a range of pixels with the same color
 * Parameters: color (packed 32-bit RGB/RGBW), first (start index, default 0), count (number of pixels, default 0 = fill to end)
 */
PHP_METHOD(NeoPixel, fill)
{
	zend_long color, first = 0, count = 0;
	neopixel_object *intern;
	
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_LONG(color)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(first)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();
	
	intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Check if pixel buffer exists */
	if (!intern->data->pixels) {
		zend_throw_exception(microcontroller_exception_ce, 
			"Pixel buffer not allocated", 0);
		RETURN_THROWS();
	}
	
	/* Validate first index */
	if (first < 0 || first >= intern->data->numLEDs) {
		zend_throw_exception(microcontroller_exception_ce, 
			"First index out of range", 0);
		RETURN_THROWS();
	}
	
	/* Calculate end index */
	uint16_t end;
	if (count == 0) {
		/* Fill to end of strip */
		end = intern->data->numLEDs;
	} else {
		/* Fill specific count */
		end = first + count;
		if (end > intern->data->numLEDs) {
			end = intern->data->numLEDs;
		}
	}
	
	/* Extract RGB(W) components from packed color */
	uint8_t r = (color >> 16) & 0xFF;
	uint8_t g = (color >> 8) & 0xFF;
	uint8_t b = color & 0xFF;
	uint8_t w = (color >> 24) & 0xFF; /* White component for RGBW */
	
	/* Fill the range using setPixelColor logic */
	int bytes_per_pixel = (intern->data->wOffset == intern->data->rOffset) ? 3 : 4;
	
	for (uint16_t i = first; i < end; i++) {
		uint8_t *p = &intern->data->pixels[i * bytes_per_pixel];
		p[intern->data->rOffset] = r;
		p[intern->data->gOffset] = g;
		p[intern->data->bOffset] = b;
		if (bytes_per_pixel == 4) {
			p[intern->data->wOffset] = w;
		}
	}
}

/**
 * getPixelColor() - Read back a pixel's color as a packed 32-bit value
 * Returns 32-bit color with brightness compensation applied
 */
PHP_METHOD(NeoPixel, getPixelColor)
{
	zend_long n;
	neopixel_object *intern;
	
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();
	
	intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Check bounds */
	if (n < 0 || n >= intern->data->numLEDs) {
		RETURN_LONG(0); /* Out of bounds returns 0 (black) */
	}
	
	/* Check if pixel buffer exists */
	if (!intern->data->pixels) {
		RETURN_LONG(0);
	}
	
	/* Get pointer to pixel data */
	int bytes_per_pixel = (intern->data->wOffset == intern->data->rOffset) ? 3 : 4;
	uint8_t *p = &intern->data->pixels[n * bytes_per_pixel];
	
	uint32_t result;
	
	/* Return raw pixel data (brightness is applied during show(), not stored) */
	if (bytes_per_pixel == 4) {
		/* RGBW pixel */
		result = ((uint32_t)p[intern->data->wOffset] << 24) | 
		         ((uint32_t)p[intern->data->rOffset] << 16) | 
		         ((uint32_t)p[intern->data->gOffset] << 8) | 
		         (uint32_t)p[intern->data->bOffset];
	} else {
		/* RGB pixel */
		result = ((uint32_t)p[intern->data->rOffset] << 16) | 
		         ((uint32_t)p[intern->data->gOffset] << 8) | 
		         (uint32_t)p[intern->data->bOffset];
	}
	
	RETURN_LONG(result);
}

/**
 * setBrightness() - Set global brightness
 * Parameter: b (0-255, where 0 = darkest, 255 = brightest)
 * Note: Brightness is applied during show(), not stored in pixel data
 */
PHP_METHOD(NeoPixel, setBrightness)
{
	zend_long b;
	neopixel_object *intern;
	
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(b)
	ZEND_PARSE_PARAMETERS_END();

	intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	/* Clamp brightness to 0-255 */
	if (b < 0) b = 0;
	if (b > 255) b = 255;
	
	/* Store brightness value (applied during show()) */
	intern->data->brightness = (uint8_t)b;
}

/**
 * getBrightness() - Get current global brightness
 * Returns: 0-255 (0 = darkest, 255 = brightest)
 */
PHP_METHOD(NeoPixel, getBrightness)
{
	neopixel_object *intern;
	
	ZEND_PARSE_PARAMETERS_NONE();
	
	intern = Z_NEOPIXEL_P(ZEND_THIS);
	
	RETURN_LONG(intern->data->brightness);
}

/* ===== Module Initialization ===== */

/* PHP_MINIT_FUNCTION - Called when PHP starts up */
PHP_MINIT_FUNCTION(phpixel)
{
	/* Register MicrocontrollerException class using helper from arginfo.h */
	microcontroller_exception_ce = register_class_MicrocontrollerException(zend_ce_exception);
	
	/* Register NeoPixel class using helper from arginfo.h */
	neopixel_ce = register_class_NeoPixel();
	
	/* Set up our custom object handlers */
	memcpy(&neopixel_object_handlers, zend_get_std_object_handlers(), 
		   sizeof(zend_object_handlers));
	
	/* Set the create and free handlers */
	neopixel_object_handlers.offset = XtOffsetOf(neopixel_object, std);
	neopixel_object_handlers.free_obj = neopixel_free_object;
	neopixel_ce->create_object = neopixel_create_object;
	
	return SUCCESS;
}

/* PHP_RINIT_FUNCTION - Called at the start of each request */
PHP_RINIT_FUNCTION(phpixel)
{
#if defined(ZTS) && defined(COMPILE_DL_PHPIXEL)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif

	return SUCCESS;
}

/* PHP_MINFO_FUNCTION - Called for phpinfo() */
PHP_MINFO_FUNCTION(phpixel)
{
	php_info_print_table_start();
	php_info_print_table_header(2, "phpixel support", "enabled");
	php_info_print_table_row(2, "Version", PHP_PHPPIXEL_VERSION);
	php_info_print_table_row(2, "NeoPixel Class", "available");
	php_info_print_table_end();
}

/* ===== SPI Helper Functions ===== */

/**
 * Open SPI device
 * Returns file descriptor on success, -1 on failure
 */
static int spi_open(const char* device)
{
	int fd = open(device, O_RDWR);
	if (fd < 0) {
		return -1;
	}
	
	/* Set SPI mode */
	unsigned char mode = SPI_MODE_0;
	if (ioctl(fd, SPI_IOC_WR_MODE, &mode) < 0) {
		close(fd);
		return -1;
	}
	
	/* Set SPI speed */
	unsigned int speed = SPI_SPEED_HZ;
	if (ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed) < 0) {
		close(fd);
		return -1;
	}
	
	/* Set bits per word */
	unsigned char bits = 8;
	if (ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits) < 0) {
		close(fd);
		return -1;
	}
	
	return fd;
}

/**
 * Close SPI device
 */
static void spi_close(int fd)
{
	if (fd >= 0) {
		close(fd);
	}
}

/**
 * Write data to SPI
 * Returns 1 on success, 0 on failure
 */
static int spi_write(int fd, unsigned char* data, int len)
{
	struct spi_ioc_transfer transfer = {
		.tx_buf = (unsigned long)data,
		.rx_buf = 0,
		.len = len,
		.speed_hz = SPI_SPEED_HZ,
		.delay_usecs = 0,
		.bits_per_word = 8,
	};
	
	int ret = ioctl(fd, SPI_IOC_MESSAGE(1), &transfer);
	return (ret == len) ? 1 : 0;
}

/**
 * Encode a byte for WS2812 protocol over SPI
 * Each bit becomes a byte: 1 = 0b11111100, 0 = 0b11000000
 * This creates the timing pattern needed for WS2812 LEDs
 */
static void encode_ws2812_byte(unsigned char byte, unsigned char* output)
{
	for (int i = 7; i >= 0; i--) {
		output[7 - i] = (byte & (1 << i)) ? 0b11111100 : 0b11000000;
	}
}

/* ===== Pixel Type Parsing ===== */

/**
 * Parse pixel type string and set color offsets
 * Returns 1 on success, 0 on failure
 * 
 * Supported formats:
 * RGB, RBG, GRB, GBR, BRG, BGR (3 bytes per pixel)
 * RGBW, RBGW, GRBW, GBRW, BRGW, BGRW (4 bytes per pixel)
 * WRGB, WRBG, WGRB, WGBR, WBRG, WBGR (4 bytes per pixel)
 */
static int parse_pixel_type(const char* type, uint8_t* r, uint8_t* g, uint8_t* b, uint8_t* w)
{
	size_t len = strlen(type);
	
	/* Must be 3 or 4 characters */
	if (len != 3 && len != 4) {
		return 0;
	}
	
	/* Parse each character position */
	for (size_t i = 0; i < len; i++) {
		switch (type[i]) {
			case 'R':
			case 'r':
				*r = (uint8_t)i;
				break;
			case 'G':
			case 'g':
				*g = (uint8_t)i;
				break;
			case 'B':
			case 'b':
				*b = (uint8_t)i;
				break;
			case 'W':
			case 'w':
				*w = (uint8_t)i;
				break;
			default:
				return 0; /* Invalid character */
		}
	}
	
	/* For RGB (3-byte), W offset should equal R offset */
	if (len == 3) {
		*w = *r;
	}
	
	return 1; /* Success */
}

/**
 * Update pixel type - adapted from Adafruit_NeoPixel::updateType()
 * Sets color offsets based on pixel type string
 * If bytes-per-pixel changes and pixels already allocated, reallocates buffer
 */
static void update_type(neopixel_data* data, const char* type)
{
	bool oldThreeBytesPerPixel = (data->wOffset == data->rOffset);
	
	/* Parse the pixel type string to get offsets */
	uint8_t r, g, b, w;
	if (!parse_pixel_type(type, &r, &g, &b, &w)) {
		/* Invalid type - keep existing offsets */
		return;
	}
	
	/* Update offsets */
	data->rOffset = r;
	data->gOffset = g;
	data->bOffset = b;
	data->wOffset = w;
	
	/* If bytes-per-pixel has changed (and pixel data was previously allocated),
	 * re-allocate to new size. Will clear any data. */
	if (data->pixels) {
		bool newThreeBytesPerPixel = (data->wOffset == data->rOffset);
		if (newThreeBytesPerPixel != oldThreeBytesPerPixel) {
			/* Need to reallocate with new byte count */
			uint16_t newNumBytes = data->numLEDs * (newThreeBytesPerPixel ? 3 : 4);
			uint8_t* newPixels = (uint8_t *)emalloc(newNumBytes);
			if (newPixels) {
				efree(data->pixels);
				data->pixels = newPixels;
				data->numBytes = newNumBytes;
				memset(data->pixels, 0, data->numBytes);
			}
		}
	}
}

/* Module entry - defines the extension */
zend_module_entry phpixel_module_entry = {
	STANDARD_MODULE_HEADER,
	"phpixel",                    /* Extension name */
	NULL,                         /* No module-level functions (only classes) */
	PHP_MINIT(phpixel),           /* Module initialization */
	NULL,                         /* Module shutdown */
	PHP_RINIT(phpixel),           /* Request initialization */
	NULL,                         /* Request shutdown */
	PHP_MINFO(phpixel),           /* Module info */
	PHP_PHPPIXEL_VERSION,         /* Version */
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_PHPIXEL
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(phpixel)
#endif
