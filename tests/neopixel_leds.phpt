--TEST--
NeoPixel LED control methods (setPixelColor, clear, show)
--EXTENSIONS--
phpixel
--FILE--
<?php
// Create a NeoPixel strip
$strip = new NeoPixel(5, '/dev/spidev1.0', 'GRB');

// Test clear()
$strip->clear();
echo "Clear called successfully\n";

// Test setPixelColor() with RGB
$strip->setPixelColor(0, 255, 0, 0);    // Red
$strip->setPixelColor(1, 0, 255, 0);    // Green
$strip->setPixelColor(2, 0, 0, 255);    // Blue
$strip->setPixelColor(3, 255, 255, 0);  // Yellow
$strip->setPixelColor(4, 128, 0, 128);  // Purple
echo "Set 5 pixels with different colors\n";

// Test setPixelColor() with RGBW (w parameter)
$strip->setPixelColor(0, 255, 255, 255, 255);  // All channels max
echo "Set pixel 0 with RGBW\n";

// Test invalid pixel index
try {
    $strip->setPixelColor(10, 255, 0, 0);
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception for invalid index (expected): " . $e->getMessage() . "\n";
}

// Test show() before begin() - should fail
try {
    $strip->show();
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception for show() before begin() (expected): " . $e->getMessage() . "\n";
}

// Now initialize and test show()
try {
    $strip->begin();
    $strip->show();
    echo "Show called successfully after begin()\n";
} catch (MicrocontrollerException $e) {
    // May fail if SPI device doesn't exist
    echo "Show failed (may be expected if no SPI device): " . $e->getMessage() . "\n";
}

// Test clear again
$strip->clear();
echo "Clear called again successfully\n";

echo "DONE\n";
?>
--EXPECTF--
Clear called successfully
Set 5 pixels with different colors
Set pixel 0 with RGBW
Exception for invalid index (expected): Pixel index out of range
Exception for show() before begin() (expected): SPI device not initialized. Call begin() first.
%s
Clear called again successfully
DONE

