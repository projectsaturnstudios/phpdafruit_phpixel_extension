<?php

/**
 * @generate-class-entries
 * @undocumentable
 */

class MicrocontrollerException extends Exception
{
}

class NeoPixel
{
    public function __construct(int $numPixels, string $devicePath, string $type) {}
    public function begin(): void {}
    public function updateLength(int $n): void {}
    public function updateType(string $type): void {}
    public function setPixelColor(int $n, int $r, int $g, int $b, int $w = 0): void {}
    public function fill(int $color, int $first = 0, int $count = 0): void {}
    public function getPixelColor(int $n): int {}
    public function setBrightness(int $b): void {}
    public function getBrightness(): int {}
    public function clear(): void {}
    public function show(): void {}
    public function getPixelCount(): int {}
    public function getDevicePath(): string {}
    public function getPixelType(): string {}
    public function setDevicePath(string $path): void {}
}
