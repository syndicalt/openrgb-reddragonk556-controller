/*---------------------------------------------------------*\
| RGBController_RedragonK556.h                              |
|                                                           |
|   RGBController for Redragon K556 Devarajas RGB keyboard  |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "RedragonK556Controller.h"

class RGBController_RedragonK556 : public RGBController
{
public:
    RGBController_RedragonK556(RedragonK556Controller* controller_ptr);
    ~RGBController_RedragonK556();

    void        SetupZones();

    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    RedragonK556Controller*  controller;
};
