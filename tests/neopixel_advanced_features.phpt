--TEST--
NeoPixel fill(), getPixelColor(), setBrightness(), and getBrightness() methods
--EXTENSIONS--
phpixel
--FILE--
<?php

echo "=== Testing fill() method ===\n";

// Create RGB strip
$strip = new NeoPixel(10, '/dev/spidev1.0', 'GRB');

// Test fill with color 0xFF0000 (red in packed format)
$strip->fill(0xFF0000); // Fill all with red
echo "Filled all pixels with red\n";

// Test fill with first parameter
$strip->fill(0x00FF00, 3); // Fill from pixel 3 to end with green
echo "Filled pixels 3-9 with green\n";

// Test fill with first and count parameters
$strip->fill(0x0000FF, 5, 3); // Fill pixels 5, 6, 7 with blue
echo "Filled pixels 5-7 with blue\n";

// Test fill out of bounds (should throw exception)
try {
    $strip->fill(0xFF0000, 15); // First index out of range
    echo "ERROR: Should have thrown exception for out of range\n";
} catch (MicrocontrollerException $e) {
    echo "Correctly threw exception: " . $e->getMessage() . "\n";
}

echo "\n=== Testing getPixelColor() method ===\n";

// Set a pixel and read it back
$strip->setPixelColor(0, 255, 128, 64);
$color = $strip->getPixelColor(0);
printf("Set pixel 0 to RGB(255,128,64), got back: 0x%06X\n", $color);

// Expected: (255 << 16) | (128 << 8) | 64 = 0xFF8040
$expected = (255 << 16) | (128 << 8) | 64;
if ($color === $expected) {
    echo "✓ Color matches expected value\n";
} else {
    printf("✗ Color mismatch! Expected 0x%06X, got 0x%06X\n", $expected, $color);
}

// Test out of bounds
$color = $strip->getPixelColor(100);
echo "Out of bounds pixel returns: 0x" . dechex($color) . " (should be 0)\n";

echo "\n=== Testing setBrightness() and getBrightness() ===\n";

// Test default brightness (should be 255 = full)
$brightness = $strip->getBrightness();
echo "Default brightness: $brightness\n";

// Set brightness to 128 (50%)
$strip->setBrightness(128);
echo "Set brightness to 128\n";
$brightness = $strip->getBrightness();
echo "Current brightness: $brightness\n";

// Set a pixel - getPixelColor returns raw value (brightness applied in show())
$strip->setPixelColor(1, 200, 100, 50);
$color = $strip->getPixelColor(1);
printf("Set pixel RGB(200,100,50), getPixelColor returns: 0x%06X\n", $color);

// Set brightness to 255 (100%)
$strip->setBrightness(255);
echo "Set brightness to 255\n";
$brightness = $strip->getBrightness();
echo "Current brightness: $brightness\n";

// Set brightness to 0 (off)
$strip->setBrightness(0);
echo "Set brightness to 0\n";
$brightness = $strip->getBrightness();
echo "Current brightness: $brightness\n";

// Test clamping (should accept values outside 0-255)
$strip->setBrightness(300);
$brightness = $strip->getBrightness();
echo "Set brightness to 300, clamped to: $brightness\n";

$strip->setBrightness(-50);
$brightness = $strip->getBrightness();
echo "Set brightness to -50, clamped to: $brightness\n";

echo "\n=== Testing RGBW with fill() ===\n";

// Create RGBW strip
$stripRGBW = new NeoPixel(5, '/dev/spidev1.0', 'GRBW');

// Fill with white component (0xWWRRGGBB format)
$stripRGBW->fill(0xFF123456); // White=255, R=18, G=52, B=86
echo "Filled RGBW strip with W=255, R=18, G=52, B=86\n";

// Read back
$color = $stripRGBW->getPixelColor(0);
printf("RGBW pixel color: 0x%08X\n", $color);

echo "\n=== Integration test: fill + brightness ===\n";

// Create new strip
$strip2 = new NeoPixel(8, '/dev/spidev1.0', 'RGB');

// Set brightness first
$strip2->setBrightness(127); // ~50%
echo "Set brightness to 127\n";

// Fill with color
$strip2->fill(0xFF00FF, 0, 4); // Magenta on first 4 pixels
echo "Filled first 4 pixels with magenta\n";

// getPixelColor returns raw value (brightness is applied during show())
$color = $strip2->getPixelColor(2);
printf("Pixel 2 raw color: 0x%06X (brightness applied in show())\n", $color);

echo "\n=== All tests passed! ===\n";

?>
--EXPECT--
=== Testing fill() method ===
Filled all pixels with red
Filled pixels 3-9 with green
Filled pixels 5-7 with blue
Correctly threw exception: First index out of range

=== Testing getPixelColor() method ===
Set pixel 0 to RGB(255,128,64), got back: 0xFF8040
✓ Color matches expected value
Out of bounds pixel returns: 0x0 (should be 0)

=== Testing setBrightness() and getBrightness() ===
Default brightness: 255
Set brightness to 128
Current brightness: 128
Set pixel RGB(200,100,50), getPixelColor returns: 0xC86432
Set brightness to 255
Current brightness: 255
Set brightness to 0
Current brightness: 0
Set brightness to 300, clamped to: 255
Set brightness to -50, clamped to: 0

=== Testing RGBW with fill() ===
Filled RGBW strip with W=255, R=18, G=52, B=86
RGBW pixel color: 0xFF123456

=== Integration test: fill + brightness ===
Set brightness to 127
Filled first 4 pixels with magenta
Pixel 2 raw color: 0xFF00FF (brightness applied in show())

=== All tests passed! ===

