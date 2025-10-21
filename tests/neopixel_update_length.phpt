--TEST--
NeoPixel updateLength() method
--EXTENSIONS--
phpixel
--FILE--
<?php
// Create a strip with 10 pixels
$strip = new NeoPixel(10, '/dev/spidev1.0', 'GRB');
echo "Initial pixel count: " . $strip->getPixelCount() . "\n";

// Update to 20 pixels
$strip->updateLength(20);
echo "After updateLength(20): " . $strip->getPixelCount() . "\n";

// Update to 5 pixels (shrink)
$strip->updateLength(5);
echo "After updateLength(5): " . $strip->getPixelCount() . "\n";

// Test that device path and pixel type are preserved after updateLength
echo "Device path still: " . $strip->getDevicePath() . "\n";
echo "Pixel type still: " . $strip->getPixelType() . "\n";

// Test invalid parameter
try {
    $strip->updateLength(0);
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception for 0: " . $e->getMessage() . "\n";
}

echo "DONE\n";
?>
--EXPECT--
Initial pixel count: 10
After updateLength(20): 20
After updateLength(5): 5
Device path still: /dev/spidev1.0
Pixel type still: GRB
Exception for 0: Number of pixels must be greater than 0
DONE
