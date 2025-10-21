/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 3121a07ff745ed62f0efdfad5fd148ab7d1a7160 */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_NeoPixel___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, numPixels, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, devicePath, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_begin, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_updateLength, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_updateType, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_setPixelColor, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, r, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, g, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, w, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_fill, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, color, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, first, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, count, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_getPixelColor, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_setBrightness, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_getBrightness, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NeoPixel_clear arginfo_class_NeoPixel_begin

#define arginfo_class_NeoPixel_show arginfo_class_NeoPixel_begin

#define arginfo_class_NeoPixel_getPixelCount arginfo_class_NeoPixel_getBrightness

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_getDevicePath, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NeoPixel_getPixelType arginfo_class_NeoPixel_getDevicePath

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NeoPixel_setDevicePath, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NeoPixel, __construct);
ZEND_METHOD(NeoPixel, begin);
ZEND_METHOD(NeoPixel, updateLength);
ZEND_METHOD(NeoPixel, updateType);
ZEND_METHOD(NeoPixel, setPixelColor);
ZEND_METHOD(NeoPixel, fill);
ZEND_METHOD(NeoPixel, getPixelColor);
ZEND_METHOD(NeoPixel, setBrightness);
ZEND_METHOD(NeoPixel, getBrightness);
ZEND_METHOD(NeoPixel, clear);
ZEND_METHOD(NeoPixel, show);
ZEND_METHOD(NeoPixel, getPixelCount);
ZEND_METHOD(NeoPixel, getDevicePath);
ZEND_METHOD(NeoPixel, getPixelType);
ZEND_METHOD(NeoPixel, setDevicePath);

static const zend_function_entry class_NeoPixel_methods[] = {
	ZEND_ME(NeoPixel, __construct, arginfo_class_NeoPixel___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, begin, arginfo_class_NeoPixel_begin, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, updateLength, arginfo_class_NeoPixel_updateLength, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, updateType, arginfo_class_NeoPixel_updateType, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, setPixelColor, arginfo_class_NeoPixel_setPixelColor, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, fill, arginfo_class_NeoPixel_fill, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, getPixelColor, arginfo_class_NeoPixel_getPixelColor, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, setBrightness, arginfo_class_NeoPixel_setBrightness, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, getBrightness, arginfo_class_NeoPixel_getBrightness, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, clear, arginfo_class_NeoPixel_clear, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, show, arginfo_class_NeoPixel_show, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, getPixelCount, arginfo_class_NeoPixel_getPixelCount, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, getDevicePath, arginfo_class_NeoPixel_getDevicePath, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, getPixelType, arginfo_class_NeoPixel_getPixelType, ZEND_ACC_PUBLIC)
	ZEND_ME(NeoPixel, setDevicePath, arginfo_class_NeoPixel_setDevicePath, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MicrocontrollerException_methods[] = {
	ZEND_FE_END
};

static zend_class_entry *register_class_MicrocontrollerException(zend_class_entry *class_entry_Exception)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "MicrocontrollerException", class_MicrocontrollerException_methods);
	class_entry = zend_register_internal_class_ex(&ce, class_entry_Exception);

	return class_entry;
}

static zend_class_entry *register_class_NeoPixel(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NeoPixel", class_NeoPixel_methods);
	class_entry = zend_register_internal_class(&ce);

	return class_entry;
}
