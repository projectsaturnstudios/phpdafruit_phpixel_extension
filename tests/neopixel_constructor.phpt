--TEST--
NeoPixel constructor and getPixelCount() method
--EXTENSIONS--
phpixel
--FILE--
<?php
// Test creating NeoPixel instances with SPI device paths and pixel types
$strip1 = new NeoPixel(15, '/dev/spidev1.0', 'GRB');
$strip2 = new NeoPixel(2, '/dev/spidev2.0', 'RGB');
$strip3 = new NeoPixel(100, '/dev/spidev0.0', 'GRBW');

// Test getPixelCount returns correct values
var_dump($strip1->getPixelCount());
var_dump($strip2->getPixelCount());
var_dump($strip3->getPixelCount());

// Test getDevicePath returns correct values
var_dump($strip1->getDevicePath());
var_dump($strip2->getDevicePath());
var_dump($strip3->getDevicePath());

// Test getPixelType returns correct values
var_dump($strip1->getPixelType());
var_dump($strip2->getPixelType());
var_dump($strip3->getPixelType());

// Test that instances are independent
echo "Strip 1: " . $strip1->getPixelCount() . " pixels on device " . $strip1->getDevicePath() . " type " . $strip1->getPixelType() . "\n";
echo "Strip 2: " . $strip2->getPixelCount() . " pixels on device " . $strip2->getDevicePath() . " type " . $strip2->getPixelType() . "\n";
echo "Strip 3: " . $strip3->getPixelCount() . " pixels on device " . $strip3->getDevicePath() . " type " . $strip3->getPixelType() . "\n";

echo "DONE\n";
?>
--EXPECT--
int(15)
int(2)
int(100)
string(14) "/dev/spidev1.0"
string(14) "/dev/spidev2.0"
string(14) "/dev/spidev0.0"
string(3) "GRB"
string(3) "RGB"
string(4) "GRBW"
Strip 1: 15 pixels on device /dev/spidev1.0 type GRB
Strip 2: 2 pixels on device /dev/spidev2.0 type RGB
Strip 3: 100 pixels on device /dev/spidev0.0 type GRBW
DONE
