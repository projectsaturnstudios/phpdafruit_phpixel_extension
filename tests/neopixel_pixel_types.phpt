--TEST--
NeoPixel pixel type validation and buffer sizing
--EXTENSIONS--
phpixel
--FILE--
<?php
// Test RGB (3-byte) pixel types
$rgb_strip = new NeoPixel(10, '/dev/spidev1.0', 'RGB');
echo "RGB strip created with " . $rgb_strip->getPixelCount() . " pixels, type: " . $rgb_strip->getPixelType() . "\n";

$grb_strip = new NeoPixel(10, '/dev/spidev1.0', 'GRB');
echo "GRB strip created with " . $grb_strip->getPixelCount() . " pixels, type: " . $grb_strip->getPixelType() . "\n";

$bgr_strip = new NeoPixel(10, '/dev/spidev1.0', 'BGR');
echo "BGR strip created with " . $bgr_strip->getPixelCount() . " pixels, type: " . $bgr_strip->getPixelType() . "\n";

// Test RGBW (4-byte) pixel types
$rgbw_strip = new NeoPixel(10, '/dev/spidev1.0', 'RGBW');
echo "RGBW strip created with " . $rgbw_strip->getPixelCount() . " pixels, type: " . $rgbw_strip->getPixelType() . "\n";

$grbw_strip = new NeoPixel(10, '/dev/spidev1.0', 'GRBW');
echo "GRBW strip created with " . $grbw_strip->getPixelCount() . " pixels, type: " . $grbw_strip->getPixelType() . "\n";

$wrgb_strip = new NeoPixel(10, '/dev/spidev1.0', 'WRGB');
echo "WRGB strip created with " . $wrgb_strip->getPixelCount() . " pixels, type: " . $wrgb_strip->getPixelType() . "\n";

// Test case insensitivity
$lowercase_strip = new NeoPixel(10, '/dev/spidev1.0', 'grb');
echo "Lowercase 'grb' strip created with " . $lowercase_strip->getPixelCount() . " pixels, type: " . $lowercase_strip->getPixelType() . "\n";

$mixed_strip = new NeoPixel(10, '/dev/spidev1.0', 'GrBw');
echo "Mixed case 'GrBw' strip created with " . $mixed_strip->getPixelCount() . " pixels, type: " . $mixed_strip->getPixelType() . "\n";

echo "DONE\n";
?>
--EXPECT--
RGB strip created with 10 pixels, type: RGB
GRB strip created with 10 pixels, type: GRB
BGR strip created with 10 pixels, type: BGR
RGBW strip created with 10 pixels, type: RGBW
GRBW strip created with 10 pixels, type: GRBW
WRGB strip created with 10 pixels, type: WRGB
Lowercase 'grb' strip created with 10 pixels, type: grb
Mixed case 'GrBw' strip created with 10 pixels, type: GrBw
DONE

