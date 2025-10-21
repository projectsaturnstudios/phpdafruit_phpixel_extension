--TEST--
NeoPixel begin() method
--EXTENSIONS--
phpixel
--FILE--
<?php
// Create a NeoPixel strip
$strip = new NeoPixel(10, '/dev/spidev1.0', 'GRB');

// Test that we can call begin()
// Note: May fail if SPI device doesn't exist or lacks permissions
try {
    $strip->begin();
    echo "Begin called successfully\n";
} catch (MicrocontrollerException $e) {
    // Expected if SPI device doesn't exist or no permissions
    if (strpos($e->getMessage(), 'Failed to open SPI device') !== false) {
        echo "Begin failed (expected - no SPI device or no permissions)\n";
    } else {
        echo "Unexpected exception: " . $e->getMessage() . "\n";
    }
}

// Test that strip still has correct properties after begin() call
echo "Pixel count after begin: " . $strip->getPixelCount() . "\n";
echo "Device path after begin: " . $strip->getDevicePath() . "\n";
echo "Pixel type after begin: " . $strip->getPixelType() . "\n";

echo "DONE\n";
?>
--EXPECTF--
%s
Pixel count after begin: 10
Device path after begin: /dev/spidev1.0
Pixel type after begin: GRB
DONE
