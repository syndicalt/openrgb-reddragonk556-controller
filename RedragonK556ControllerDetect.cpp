/*---------------------------------------------------------*\
| RedragonK556ControllerDetect.cpp                          |
|                                                           |
|   Detector for Redragon K556 Devarajas RGB keyboard       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "Detector.h"
#include "RedragonK556Controller.h"
#include "RGBController_RedragonK556.h"

#define REDRAGON_K556_VID              0x0C45
#define REDRAGON_K556_PID              0x5004
#define REDRAGON_K556_USAGE_PAGE       0xFF1C

void DetectRedragonK556(hid_device_info* info, const std::string& /*name*/)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        RedragonK556Controller*     controller     = new RedragonK556Controller(dev, info->path);
        RGBController_RedragonK556* rgb_controller = new RGBController_RedragonK556(controller);

        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR_IP("Redragon K556 Devarajas", DetectRedragonK556, REDRAGON_K556_VID, REDRAGON_K556_PID, 1, REDRAGON_K556_USAGE_PAGE);
