#!/usr/bin/env php
<?php
/**
 * Dual Device LED Demo - Jetson Orin Edition
 * 
 * Device Setup:
 * - RGB Strip: 15 pixels on /dev/spidev0.0 (RGB order)
 * - RGB Fan: 2 pixels on /dev/spidev1.0 (GRB order)
 * 
 * Features Demonstrated:
 * - Synchronized effects across multiple devices
 * - fill() for fast color changes
 * - setBrightness() for dimming effects
 * - getPixelColor() for reading state
 * - Independent device control
 */

echo "\n";
echo "╔════════════════════════════════════════════════════════════╗\n";
echo "║        🌈 DUAL DEVICE LED DEMO - JETSON ORIN 🌈           ║\n";
echo "╚════════════════════════════════════════════════════════════╝\n";
echo "\n";

// Initialize devices
echo "🔧 Initializing devices...\n";
$strip = new NeoPixel(15, '/dev/spidev0.0', 'RGB');
$fan = new NeoPixel(2, '/dev/spidev1.0', 'GRB');

try {
    $strip->begin();
    echo "  ✓ RGB Strip (15 pixels) ready on SPI0\n";
} catch (MicrocontrollerException $e) {
    die("  ✗ Strip failed: " . $e->getMessage() . "\n");
}

try {
    $fan->begin();
    echo "  ✓ RGB Fan (2 pixels) ready on SPI1\n";
} catch (MicrocontrollerException $e) {
    die("  ✗ Fan failed: " . $e->getMessage() . "\n");
}

echo "\n";

// Helper function for smooth transitions
function smoothShow($strip, $fan) {
    $strip->show();
    $fan->show();
    usleep(10000); // 10ms for smooth visuals
}

// ═══════════════════════════════════════════════════════════════
// Demo 1: Color Wave Sync
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 1: Color Wave - Strip & Fan Synchronized\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

$colors = [
    ['name' => 'Red',     'value' => 0xFF0000],
    ['name' => 'Orange',  'value' => 0xFF8000],
    ['name' => 'Yellow',  'value' => 0xFFFF00],
    ['name' => 'Green',   'value' => 0x00FF00],
    ['name' => 'Cyan',    'value' => 0x00FFFF],
    ['name' => 'Blue',    'value' => 0x0000FF],
    ['name' => 'Purple',  'value' => 0x8000FF],
    ['name' => 'Magenta', 'value' => 0xFF00FF],
];

foreach ($colors as $color) {
    echo "  🌈 {$color['name']}...\n";
    $strip->fill($color['value']);
    $fan->fill($color['value']);
    smoothShow($strip, $fan);
    usleep(500000); // 0.5s per color
}

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Demo 2: Brightness Fade
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 2: Breathing Effect - Brightness Fade\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

// Set to white
$strip->fill(0xFFFFFF);
$fan->fill(0xFFFFFF);

echo "  💨 Breathing in (fade up)...\n";
for ($brightness = 0; $brightness <= 255; $brightness += 5) {
    $strip->setBrightness($brightness);
    $fan->setBrightness($brightness);
    smoothShow($strip, $fan);
}

echo "  💨 Breathing out (fade down)...\n";
for ($brightness = 255; $brightness >= 0; $brightness -= 5) {
    $strip->setBrightness($brightness);
    $fan->setBrightness($brightness);
    smoothShow($strip, $fan);
}

// Reset brightness
$strip->setBrightness(255);
$fan->setBrightness(255);

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Demo 3: Chase Effect - Strip to Fan
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 3: Chase Effect - Energy Transfer\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

for ($run = 0; $run < 3; $run++) {
    echo "  ⚡ Run " . ($run + 1) . "/3...\n";
    
    // Chase down the strip
    for ($i = 0; $i < 15; $i++) {
        $strip->clear();
        $strip->setPixelColor($i, 0, 255, 255); // Cyan
        $strip->show();
        usleep(50000); // 50ms
    }
    
    // "Transfer" to fan
    echo "    → Transfer to fan!\n";
    $strip->clear();
    $strip->show();
    
    // Fan blink sequence
    for ($blink = 0; $blink < 3; $blink++) {
        $fan->fill(0x00FFFF); // Cyan
        $fan->show();
        usleep(100000);
        $fan->clear();
        $fan->show();
        usleep(100000);
    }
}

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Demo 4: Independent Brightness Control
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 4: Independent Control - Strip Bright, Fan Dim\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

$strip->fill(0xFF0000); // Red
$fan->fill(0xFF0000);   // Red

echo "  Strip at 100%, Fan at 25%\n";
$strip->setBrightness(255);
$fan->setBrightness(64);
smoothShow($strip, $fan);
sleep(2);

echo "  Strip at 25%, Fan at 100%\n";
$strip->setBrightness(64);
$fan->setBrightness(255);
smoothShow($strip, $fan);
sleep(2);

// Reset
$strip->setBrightness(255);
$fan->setBrightness(255);

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Demo 5: Rainbow on Strip, Color Match on Fan
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 5: Rainbow Strip - Fan Matches First Pixel\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

$rainbow = [
    0xFF0000, // Red
    0xFF7F00, // Orange
    0xFFFF00, // Yellow
    0x00FF00, // Green
    0x0000FF, // Blue
    0x4B0082, // Indigo
    0x9400D3, // Violet
];

for ($offset = 0; $offset < 30; $offset++) {
    // Set rainbow on strip
    for ($i = 0; $i < 15; $i++) {
        $colorIdx = ($i + $offset) % count($rainbow);
        $color = $rainbow[$colorIdx];
        $r = ($color >> 16) & 0xFF;
        $g = ($color >> 8) & 0xFF;
        $b = $color & 0xFF;
        $strip->setPixelColor($i, $r, $g, $b);
    }
    
    // Fan matches first pixel color
    $firstColor = $strip->getPixelColor(0);
    $fan->fill($firstColor);
    
    smoothShow($strip, $fan);
    usleep(100000); // 100ms
}

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Demo 6: Fill Segments - Progressive Loading
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 6: Progressive Fill - Loading Bar Effect\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

$strip->clear();
$fan->clear();
smoothShow($strip, $fan);

// Fill strip in segments
$segmentSize = 3;
for ($start = 0; $start < 15; $start += $segmentSize) {
    $count = min($segmentSize, 15 - $start);
    echo "  📊 Loading: " . round(($start / 15) * 100) . "%\n";
    
    $strip->fill(0x00FF00, $start, $count); // Green
    $strip->show();
    
    // Fan shows progress as percentage brightness
    $progress = round(($start / 15) * 255);
    $fan->setBrightness($progress);
    $fan->fill(0x00FF00);
    $fan->show();
    
    usleep(300000); // 300ms
}

echo "  📊 Loading: 100% ✓\n";
$fan->setBrightness(255);
$fan->show();
sleep(1);

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Demo 7: Status Indicators - Real-World Use Case
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "Demo 7: Status Indicators - System Monitoring\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

$states = [
    ['name' => 'Idle',      'strip_color' => 0x404040, 'fan_color' => 0x000080, 'brightness' => 128],
    ['name' => 'Processing','strip_color' => 0xFFFF00, 'fan_color' => 0xFFFF00, 'brightness' => 255],
    ['name' => 'Warning',   'strip_color' => 0xFF8000, 'fan_color' => 0xFF8000, 'brightness' => 255],
    ['name' => 'Error',     'strip_color' => 0xFF0000, 'fan_color' => 0xFF0000, 'brightness' => 255],
    ['name' => 'Success',   'strip_color' => 0x00FF00, 'fan_color' => 0x00FF00, 'brightness' => 255],
];

foreach ($states as $state) {
    echo "  📡 Status: {$state['name']}\n";
    
    $strip->setBrightness($state['brightness']);
    $fan->setBrightness($state['brightness']);
    
    $strip->fill($state['strip_color']);
    $fan->fill($state['fan_color']);
    
    smoothShow($strip, $fan);
    
    // Error state blinks
    if ($state['name'] === 'Error') {
        for ($i = 0; $i < 3; $i++) {
            usleep(200000);
            $strip->setBrightness(0);
            $fan->setBrightness(0);
            smoothShow($strip, $fan);
            usleep(200000);
            $strip->setBrightness(255);
            $fan->setBrightness(255);
            smoothShow($strip, $fan);
        }
    } else {
        sleep(1);
    }
}

echo "\n";

// ═══════════════════════════════════════════════════════════════
// Finale: Synchronized Shutdown
// ═══════════════════════════════════════════════════════════════
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
echo "🎬 Finale: Synchronized Shutdown Sequence\n";
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

// White flash
$strip->fill(0xFFFFFF);
$fan->fill(0xFFFFFF);
smoothShow($strip, $fan);
usleep(500000);

// Fade to black
echo "  💫 Fading out...\n";
for ($brightness = 255; $brightness >= 0; $brightness -= 5) {
    $strip->setBrightness($brightness);
    $fan->setBrightness($brightness);
    smoothShow($strip, $fan);
}

// Clear everything
$strip->clear();
$fan->clear();
$strip->show();
$fan->show();

echo "\n";
echo "╔════════════════════════════════════════════════════════════╗\n";
echo "║                    ✨ DEMO COMPLETE ✨                     ║\n";
echo "║                                                            ║\n";
echo "║  Features Demonstrated:                                    ║\n";
echo "║   ✓ Dual device synchronization                           ║\n";
echo "║   ✓ fill() for fast color changes                         ║\n";
echo "║   ✓ setBrightness() for smooth fades                      ║\n";
echo "║   ✓ getPixelColor() for state reading                     ║\n";
echo "║   ✓ Independent device control                            ║\n";
echo "║   ✓ Real-world status indicator patterns                  ║\n";
echo "╚════════════════════════════════════════════════════════════╝\n";
echo "\n";

