--TEST--
NeoPixel constructor with invalid parameters
--EXTENSIONS--
phpixel
--FILE--
<?php
// Test that zero pixels throws exception
try {
    $strip = new NeoPixel(0, '/dev/spidev1.0', 'GRB');
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception caught for 0 pixels: " . $e->getMessage() . "\n";
}

// Test that negative pixels throws exception
try {
    $strip = new NeoPixel(-5, '/dev/spidev1.0', 'GRB');
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception caught for negative pixels: " . $e->getMessage() . "\n";
}

// Test that empty device path throws exception
try {
    $strip = new NeoPixel(10, '', 'GRB');
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception caught for empty device path: " . $e->getMessage() . "\n";
}

// Test that empty pixel type throws exception
try {
    $strip = new NeoPixel(10, '/dev/spidev1.0', '');
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception caught for empty pixel type: " . $e->getMessage() . "\n";
}

// Test that invalid pixel type throws exception
try {
    $strip = new NeoPixel(10, '/dev/spidev1.0', 'XYZ');
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception caught for invalid pixel type: " . $e->getMessage() . "\n";
}

// Test that too long pixel type throws exception
try {
    $strip = new NeoPixel(10, '/dev/spidev1.0', 'RGBWX');
    echo "FAIL: Should have thrown exception\n";
} catch (MicrocontrollerException $e) {
    echo "Exception caught for too long pixel type: " . $e->getMessage() . "\n";
}

// Test that valid parameters work
try {
    $strip = new NeoPixel(10, '/dev/spidev1.0', 'GRB');
    echo "Valid creation: " . $strip->getPixelCount() . " pixels on device " . $strip->getDevicePath() . " type " . $strip->getPixelType() . "\n";
} catch (MicrocontrollerException $e) {
    echo "FAIL: Should not have thrown exception\n";
}

echo "DONE\n";
?>
--EXPECT--
Exception caught for 0 pixels: Number of pixels must be greater than 0
Exception caught for negative pixels: Number of pixels must be greater than 0
Exception caught for empty device path: Device path cannot be empty
Exception caught for empty pixel type: Pixel type cannot be empty
Exception caught for invalid pixel type: Invalid pixel type. Must be 3 or 4 characters (RGB, GRB, RGBW, etc.)
Exception caught for too long pixel type: Invalid pixel type. Must be 3 or 4 characters (RGB, GRB, RGBW, etc.)
Valid creation: 10 pixels on device /dev/spidev1.0 type GRB
DONE
