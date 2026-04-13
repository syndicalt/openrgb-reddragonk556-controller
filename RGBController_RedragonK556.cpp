/*---------------------------------------------------------*\
| RGBController_RedragonK556.cpp                            |
|                                                           |
|   RGBController for Redragon K556 Devarajas RGB keyboard  |
|   Mode IDs probed from firmware v1.07 (Sonix SN32F248B)   |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "RGBController_RedragonK556.h"

/*---------------------------------------------------------*\
| Redragon K556 full-size layout (104 keys + extras)        |
| 6 rows x 23 columns, 126 LEDs                            |
| 0xFFFFFFFF indicates an unused entry in matrix            |
\*---------------------------------------------------------*/
#define NA  0xFFFFFFFF

static unsigned int matrix_map[6][23] =
    { {   0,  NA,   1,   2,   3,   4,  NA,   5,   6,   7,   8,  NA,   9,  10,  11,  12,  14,  15,  16,  NA,  NA,  NA,  NA },
      {  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  NA,  32,  33,  34,  NA,  35,  36,  37,  38,  39,  40,  41 },
      {  42,  NA,  43,  44,  45,  46,  NA,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62 },
      {  63,  NA,  64,  65,  66,  67,  NA,  68,  69,  70,  71,  72,  73,  74,  76,  NA,  NA,  NA,  NA,  80,  81,  82,  NA },
      {  84,  NA,  86,  87,  88,  89,  NA,  90,  NA,  91,  92,  93,  94,  95,  97,  NA,  NA,  99,  NA, 101, 102, 103, 104 },
      { 105, 106, 107,  NA,  NA,  NA,  NA, 108,  NA,  NA,  NA,  NA, 109, 110, 111, 113, 119, 120, 121, 123,  NA, 124,  NA } };

/**------------------------------------------------------------------*\
    @name Redragon K556
    @category Keyboard
    @type USB
    @save :robot:
    @direct :x:
    @effects :white_check_mark:
    @detectors DetectRedragonK556
    @comment Redragon K556 Devarajas with firmware v1.07 mode mapping
\*-------------------------------------------------------------------*/

RGBController_RedragonK556::RGBController_RedragonK556(RedragonK556Controller* controller_ptr)
{
    controller                      = controller_ptr;

    name                            = "Redragon K556 Devarajas";
    vendor                          = "Redragon";
    type                            = DEVICE_TYPE_KEYBOARD;
    description                     = "Redragon K556 Devarajas RGB Keyboard";
    location                        = controller->GetDeviceLocation();
    serial                          = controller->GetSerialString();

    mode Custom;
    Custom.name                     = "Custom";
    Custom.value                    = K556_MODE_CUSTOM;
    Custom.flags                    = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    Custom.brightness_min           = K556_BRIGHTNESS_LOWEST;
    Custom.brightness_max           = K556_BRIGHTNESS_HIGHEST;
    Custom.brightness               = K556_BRIGHTNESS_HIGHEST;
    Custom.color_mode               = MODE_COLORS_PER_LED;
    modes.push_back(Custom);

    mode Static;
    Static.name                     = "Static";
    Static.value                    = K556_MODE_STATIC;
    Static.flags                    = MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_AUTOMATIC_SAVE;
    Static.brightness_min           = K556_BRIGHTNESS_LOWEST;
    Static.brightness_max           = K556_BRIGHTNESS_HIGHEST;
    Static.brightness               = K556_BRIGHTNESS_HIGHEST;
    Static.colors_min               = 1;
    Static.colors_max               = 1;
    Static.color_mode               = MODE_COLORS_MODE_SPECIFIC;
    Static.colors.resize(1);
    Static.colors[0]                = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(Static);

    mode Breathing;
    Breathing.name                  = "Breathing";
    Breathing.value                 = K556_MODE_BREATHING;
    Breathing.flags                 = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    Breathing.speed_min             = K556_SPEED_FASTEST;
    Breathing.speed_max             = K556_SPEED_SLOWEST;
    Breathing.speed                 = K556_SPEED_NORMAL;
    Breathing.brightness_min        = K556_BRIGHTNESS_LOWEST;
    Breathing.brightness_max        = K556_BRIGHTNESS_HIGHEST;
    Breathing.brightness            = K556_BRIGHTNESS_HIGHEST;
    Breathing.colors_min            = 1;
    Breathing.colors_max            = 1;
    Breathing.color_mode            = MODE_COLORS_MODE_SPECIFIC;
    Breathing.colors.resize(1);
    Breathing.colors[0]             = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(Breathing);

    mode ColorWave;
    ColorWave.name                  = "Color Wave";
    ColorWave.value                 = K556_MODE_COLOR_WAVE;
    ColorWave.flags                 = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_DIRECTION_LR | MODE_FLAG_AUTOMATIC_SAVE;
    ColorWave.speed_min             = K556_SPEED_FASTEST;
    ColorWave.speed_max             = K556_SPEED_SLOWEST;
    ColorWave.speed                 = K556_SPEED_NORMAL;
    ColorWave.brightness_min        = K556_BRIGHTNESS_LOWEST;
    ColorWave.brightness_max        = K556_BRIGHTNESS_HIGHEST;
    ColorWave.brightness            = K556_BRIGHTNESS_HIGHEST;
    ColorWave.direction             = MODE_DIRECTION_LEFT;
    ColorWave.colors_min            = 1;
    ColorWave.colors_max            = 1;
    ColorWave.color_mode            = MODE_COLORS_MODE_SPECIFIC;
    ColorWave.colors.resize(1);
    ColorWave.colors[0]             = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(ColorWave);

    mode SpectrumCycle;
    SpectrumCycle.name              = "Spectrum Cycle";
    SpectrumCycle.value             = K556_MODE_SPECTRUM_CYCLE;
    SpectrumCycle.flags             = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    SpectrumCycle.speed_min         = K556_SPEED_FASTEST;
    SpectrumCycle.speed_max         = K556_SPEED_SLOWEST;
    SpectrumCycle.speed             = K556_SPEED_NORMAL;
    SpectrumCycle.brightness_min    = K556_BRIGHTNESS_LOWEST;
    SpectrumCycle.brightness_max    = K556_BRIGHTNESS_HIGHEST;
    SpectrumCycle.brightness        = K556_BRIGHTNESS_HIGHEST;
    SpectrumCycle.color_mode        = MODE_COLORS_NONE;
    modes.push_back(SpectrumCycle);

    mode ReactiveRipple;
    ReactiveRipple.name             = "Reactive Ripple";
    ReactiveRipple.value            = K556_MODE_REACTIVE_RIPPLE;
    ReactiveRipple.flags            = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    ReactiveRipple.speed_min        = K556_SPEED_FASTEST;
    ReactiveRipple.speed_max        = K556_SPEED_SLOWEST;
    ReactiveRipple.speed            = K556_SPEED_NORMAL;
    ReactiveRipple.brightness_min   = K556_BRIGHTNESS_LOWEST;
    ReactiveRipple.brightness_max   = K556_BRIGHTNESS_HIGHEST;
    ReactiveRipple.brightness       = K556_BRIGHTNESS_HIGHEST;
    ReactiveRipple.colors_min       = 1;
    ReactiveRipple.colors_max       = 1;
    ReactiveRipple.color_mode       = MODE_COLORS_MODE_SPECIFIC;
    ReactiveRipple.colors.resize(1);
    ReactiveRipple.colors[0]        = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(ReactiveRipple);

    mode ReactiveLine;
    ReactiveLine.name               = "Reactive Line";
    ReactiveLine.value              = K556_MODE_REACTIVE_LINE;
    ReactiveLine.flags              = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    ReactiveLine.speed_min          = K556_SPEED_FASTEST;
    ReactiveLine.speed_max          = K556_SPEED_SLOWEST;
    ReactiveLine.speed              = K556_SPEED_NORMAL;
    ReactiveLine.brightness_min     = K556_BRIGHTNESS_LOWEST;
    ReactiveLine.brightness_max     = K556_BRIGHTNESS_HIGHEST;
    ReactiveLine.brightness         = K556_BRIGHTNESS_HIGHEST;
    ReactiveLine.colors_min         = 1;
    ReactiveLine.colors_max         = 1;
    ReactiveLine.color_mode         = MODE_COLORS_MODE_SPECIFIC;
    ReactiveLine.colors.resize(1);
    ReactiveLine.colors[0]          = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(ReactiveLine);

    mode Starlight;
    Starlight.name                  = "Starlight";
    Starlight.value                 = K556_MODE_STARLIGHT;
    Starlight.flags                 = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    Starlight.speed_min             = K556_SPEED_FASTEST;
    Starlight.speed_max             = K556_SPEED_SLOWEST;
    Starlight.speed                 = K556_SPEED_NORMAL;
    Starlight.brightness_min        = K556_BRIGHTNESS_LOWEST;
    Starlight.brightness_max        = K556_BRIGHTNESS_HIGHEST;
    Starlight.brightness            = K556_BRIGHTNESS_HIGHEST;
    Starlight.colors_min            = 1;
    Starlight.colors_max            = 1;
    Starlight.color_mode            = MODE_COLORS_MODE_SPECIFIC;
    Starlight.colors.resize(1);
    Starlight.colors[0]             = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(Starlight);

    mode RainbowVertical;
    RainbowVertical.name            = "Rainbow Vertical";
    RainbowVertical.value           = K556_MODE_RAINBOW_VERTICAL;
    RainbowVertical.flags           = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_HAS_DIRECTION_UD | MODE_FLAG_AUTOMATIC_SAVE;
    RainbowVertical.speed_min       = K556_SPEED_FASTEST;
    RainbowVertical.speed_max       = K556_SPEED_SLOWEST;
    RainbowVertical.speed           = K556_SPEED_NORMAL;
    RainbowVertical.brightness_min  = K556_BRIGHTNESS_LOWEST;
    RainbowVertical.brightness_max  = K556_BRIGHTNESS_HIGHEST;
    RainbowVertical.brightness      = K556_BRIGHTNESS_HIGHEST;
    RainbowVertical.direction       = MODE_DIRECTION_UP;
    RainbowVertical.color_mode      = MODE_COLORS_NONE;
    modes.push_back(RainbowVertical);

    mode Hurricane;
    Hurricane.name                  = "Hurricane";
    Hurricane.value                 = K556_MODE_HURRICANE;
    Hurricane.flags                 = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    Hurricane.speed_min             = K556_SPEED_FASTEST;
    Hurricane.speed_max             = K556_SPEED_SLOWEST;
    Hurricane.speed                 = K556_SPEED_NORMAL;
    Hurricane.brightness_min        = K556_BRIGHTNESS_LOWEST;
    Hurricane.brightness_max        = K556_BRIGHTNESS_HIGHEST;
    Hurricane.brightness            = K556_BRIGHTNESS_HIGHEST;
    Hurricane.colors_min            = 1;
    Hurricane.colors_max            = 1;
    Hurricane.color_mode            = MODE_COLORS_MODE_SPECIFIC;
    Hurricane.colors.resize(1);
    Hurricane.colors[0]             = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(Hurricane);

    mode Accumulate;
    Accumulate.name                 = "Accumulate";
    Accumulate.value                = K556_MODE_ACCUMULATE;
    Accumulate.flags                = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    Accumulate.speed_min            = K556_SPEED_FASTEST;
    Accumulate.speed_max            = K556_SPEED_SLOWEST;
    Accumulate.speed                = K556_SPEED_NORMAL;
    Accumulate.brightness_min       = K556_BRIGHTNESS_LOWEST;
    Accumulate.brightness_max       = K556_BRIGHTNESS_HIGHEST;
    Accumulate.brightness           = K556_BRIGHTNESS_HIGHEST;
    Accumulate.colors_min           = 1;
    Accumulate.colors_max           = 1;
    Accumulate.color_mode           = MODE_COLORS_MODE_SPECIFIC;
    Accumulate.colors.resize(1);
    Accumulate.colors[0]            = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(Accumulate);

    mode StarlightSlow;
    StarlightSlow.name              = "Starlight (Slow)";
    StarlightSlow.value             = K556_MODE_STARLIGHT_SLOW;
    StarlightSlow.flags             = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    StarlightSlow.speed_min         = K556_SPEED_FASTEST;
    StarlightSlow.speed_max         = K556_SPEED_SLOWEST;
    StarlightSlow.speed             = K556_SPEED_NORMAL;
    StarlightSlow.brightness_min    = K556_BRIGHTNESS_LOWEST;
    StarlightSlow.brightness_max    = K556_BRIGHTNESS_HIGHEST;
    StarlightSlow.brightness        = K556_BRIGHTNESS_HIGHEST;
    StarlightSlow.colors_min        = 1;
    StarlightSlow.colors_max        = 1;
    StarlightSlow.color_mode        = MODE_COLORS_MODE_SPECIFIC;
    StarlightSlow.colors.resize(1);
    StarlightSlow.colors[0]         = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(StarlightSlow);

    mode Visor;
    Visor.name                      = "Visor";
    Visor.value                     = K556_MODE_VISOR;
    Visor.flags                     = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR | MODE_FLAG_HAS_RANDOM_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    Visor.speed_min                 = K556_SPEED_FASTEST;
    Visor.speed_max                 = K556_SPEED_SLOWEST;
    Visor.speed                     = K556_SPEED_NORMAL;
    Visor.brightness_min            = K556_BRIGHTNESS_LOWEST;
    Visor.brightness_max            = K556_BRIGHTNESS_HIGHEST;
    Visor.brightness                = K556_BRIGHTNESS_HIGHEST;
    Visor.colors_min                = 1;
    Visor.colors_max                = 1;
    Visor.color_mode                = MODE_COLORS_MODE_SPECIFIC;
    Visor.colors.resize(1);
    Visor.colors[0]                 = ToRGBColor(0xFF, 0x00, 0x00);
    modes.push_back(Visor);

    mode RainbowCircle;
    RainbowCircle.name              = "Rainbow Circle";
    RainbowCircle.value             = K556_MODE_RAINBOW_CIRCLE;
    RainbowCircle.flags             = MODE_FLAG_HAS_SPEED | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_AUTOMATIC_SAVE;
    RainbowCircle.speed_min         = K556_SPEED_FASTEST;
    RainbowCircle.speed_max         = K556_SPEED_SLOWEST;
    RainbowCircle.speed             = K556_SPEED_NORMAL;
    RainbowCircle.brightness_min    = K556_BRIGHTNESS_LOWEST;
    RainbowCircle.brightness_max    = K556_BRIGHTNESS_HIGHEST;
    RainbowCircle.brightness        = K556_BRIGHTNESS_HIGHEST;
    RainbowCircle.color_mode        = MODE_COLORS_NONE;
    modes.push_back(RainbowCircle);

    SetupZones();
}

RGBController_RedragonK556::~RGBController_RedragonK556()
{
    for(unsigned int zone_index = 0; zone_index < zones.size(); zone_index++)
    {
        if(zones[zone_index].matrix_map != NULL)
        {
            delete zones[zone_index].matrix_map;
        }
    }

    delete controller;
}

void RGBController_RedragonK556::SetupZones()
{
    zone new_zone;

    new_zone.name               = "Keyboard";
    new_zone.type               = ZONE_TYPE_MATRIX;
    new_zone.leds_min           = 126;
    new_zone.leds_max           = 126;
    new_zone.leds_count         = 126;
    new_zone.matrix_map         = new matrix_map_type;
    new_zone.matrix_map->height = 6;
    new_zone.matrix_map->width  = 23;
    new_zone.matrix_map->map    = (unsigned int *)&matrix_map;

    zones.push_back(new_zone);

    for(int led_idx = 0; led_idx < 126; led_idx++)
    {
        led new_led;

        new_led.name = "Keyboard LED ";
        new_led.name.append(std::to_string(led_idx));

        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_RedragonK556::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_RedragonK556::DeviceUpdateLEDs()
{
    /*---------------------------------------------------------*\
    | Only send color data in Custom mode. Sending color data   |
    | in other modes resets the keyboard to Custom mode,        |
    | breaking animations.                                      |
    \*---------------------------------------------------------*/
    if(modes[active_mode].value != K556_MODE_CUSTOM)
    {
        /*---------------------------------------------------------*\
        | For non-custom modes, re-send the mode command so that    |
        | mode-specific color changes get applied to the keyboard   |
        \*---------------------------------------------------------*/
        DeviceUpdateMode();
        return;
    }

    unsigned char color_data[7 * 0x36];

    for(int led_idx = 0; led_idx < 126; led_idx++)
    {
        color_data[(3 * led_idx) + 0] = RGBGetRValue(colors[led_idx]);
        color_data[(3 * led_idx) + 1] = RGBGetGValue(colors[led_idx]);
        color_data[(3 * led_idx) + 2] = RGBGetBValue(colors[led_idx]);
    }

    controller->SetKeyboardColors(color_data, 0x36 * 7);
}

void RGBController_RedragonK556::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_RedragonK556::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_RedragonK556::DeviceUpdateMode()
{
    unsigned char red    = 0x00;
    unsigned char grn    = 0x00;
    unsigned char blu    = 0x00;
    unsigned char random = (modes[active_mode].color_mode == MODE_COLORS_RANDOM);

    if(modes[active_mode].colors.size() > 0)
    {
        red = RGBGetRValue(modes[active_mode].colors[0]);
        grn = RGBGetGValue(modes[active_mode].colors[0]);
        blu = RGBGetBValue(modes[active_mode].colors[0]);
    }

    /*---------------------------------------------------------*\
    | Invert speed: OpenRGB slider 0%=slow, 100%=fast           |
    | but K556 firmware uses 0x00=fastest, 0x0A=slowest         |
    \*---------------------------------------------------------*/
    unsigned char hw_speed = K556_SPEED_SLOWEST - modes[active_mode].speed;

    controller->SendKeyboardBegin();

    controller->SendKeyboardModeEx
            (
            modes[active_mode].value,
            modes[active_mode].brightness,
            hw_speed,
            modes[active_mode].direction,
            random,
            red,
            grn,
            blu
            );

    controller->SendKeyboardEnd();
}
