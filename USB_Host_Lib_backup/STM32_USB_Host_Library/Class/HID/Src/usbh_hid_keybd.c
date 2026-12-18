/**
 ******************************************************************************
 * @file    usbh_hid_keybd.c
 * @author  MCD Application Team
 * @brief   This file is the application layer for USB Host HID Keyboard
 * handling QWERTY and AZERTY Keyboard are supported as per the selection in
 *          usbh_hid_keybd.h
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2015 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/* BSPDependencies
- "stm32xxxxx_{eval}{discovery}{nucleo_144}.c"
- "stm32xxxxx_{eval}{discovery}_io.c"
- "stm32xxxxx_{eval}{discovery}{adafruit}_lcd.c"
- "stm32xxxxx_{eval}{discovery}_sdram.c"
EndBSPDependencies */

/* Includes ------------------------------------------------------------------*/
#include "usbh_hid_keybd.h"
#include "usbh_hid_parser.h"

/** @addtogroup USBH_LIB
 * @{
 */

/** @addtogroup USBH_CLASS
 * @{
 */

/** @addtogroup USBH_HID_CLASS
 * @{
 */

/** @defgroup USBH_HID_KEYBD
 * @brief    This file includes HID Layer Handlers for USB Host HID class.
 * @{
 */

/** @defgroup USBH_HID_KEYBD_Private_TypesDefinitions
 * @{
 */
/**
 * @}
 */

/** @defgroup USBH_HID_KEYBD_Private_Defines
 * @{
 */
/**
 * @}
 */

#define KBD_LEFT_CTRL 0x01
#define KBD_LEFT_SHIFT 0x02
#define KBD_LEFT_ALT 0x04
#define KBD_LEFT_GUI 0x08
#define KBD_RIGHT_CTRL 0x10
#define KBD_RIGHT_SHIFT 0x20
#define KBD_RIGHT_ALT 0x40
#define KBD_RIGHT_GUI 0x80
#define KBR_MAX_NBR_PRESSED 6

/** @defgroup USBH_HID_KEYBD_Private_Macros
 * @{
 */
/**
 * @}
 */

/** @defgroup USBH_HID_KEYBD_Private_FunctionPrototypes
 * @{
 */
static USBH_StatusTypeDef USBH_HID_KeybdDecode(USBH_HandleTypeDef *phost);
/**
 * @}
 */

/** @defgroup USBH_HID_KEYBD_Private_Variables
 * @{
 */

HID_KEYBD_Info_TypeDef keybd_info;
uint8_t keybd_rx_report_buf[USBH_HID_KEYBD_REPORT_SIZE];
uint8_t keybd_report_data[USBH_HID_KEYBD_REPORT_SIZE];

static const HID_Report_ItemTypedef imp_0_lctrl = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    0,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_lshift = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    1,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_lalt = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    2,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_lgui = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    3,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_rctrl = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    4,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_rshift = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    5,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_ralt = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    6,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};
static const HID_Report_ItemTypedef imp_0_rgui = {
    keybd_report_data, /*data*/
    1,                 /*size*/
    7,                 /*shift*/
    0,                 /*count (only for array items)*/
    0,                 /*signed?*/
    0,                 /*min value read can return*/
    1,                 /*max value read can return*/
    0,                 /*min vale device can report*/
    1,                 /*max value device can report*/
    1                  /*resolution*/
};

static const HID_Report_ItemTypedef imp_0_key_array = {
    keybd_report_data + 2U, /*data*/
    8,                      /*size*/
    0,                      /*shift*/
    6,                      /*count (only for array items)*/
    0,                      /*signed?*/
    0,                      /*min value read can return*/
    101,                    /*max value read can return*/
    0,                      /*min vale device can report*/
    101,                    /*max value device can report*/
    1                       /*resolution*/
};

/**
 * @brief  USBH_HID_KeybdInit
 *         The function init the HID keyboard.
 * @param  phost: Host handle
 * @retval USBH Status
 */
USBH_StatusTypeDef USBH_HID_KeybdInit(USBH_HandleTypeDef *phost) {
  uint32_t x;
  HID_HandleTypeDef *HID_Handle =
      (HID_HandleTypeDef *)phost->pActiveClass->pData;

  keybd_info.lctrl = 0U;
  keybd_info.lshift = 0U;
  keybd_info.lalt = 0U;
  keybd_info.lgui = 0U;
  keybd_info.rctrl = 0U;
  keybd_info.rshift = 0U;
  keybd_info.ralt = 0U;
  keybd_info.rgui = 0U;

  for (x = 0U; x < sizeof(keybd_report_data); x++) {
    keybd_report_data[x] = 0U;
    keybd_rx_report_buf[x] = 0U;
  }

  if (HID_Handle->length > (sizeof(keybd_report_data))) {
    HID_Handle->length = (uint16_t)(sizeof(keybd_report_data));
  }

  HID_Handle->pData = keybd_rx_report_buf;

  if ((HID_QUEUE_SIZE * sizeof(keybd_report_data)) >
      sizeof(phost->device.Data)) {
    return USBH_FAIL;
  } else {
    USBH_HID_FifoInit(&HID_Handle->fifo, phost->device.Data,
                      (uint16_t)(HID_QUEUE_SIZE * sizeof(keybd_report_data)));
  }

  return USBH_OK;
}

/**
 * @brief  USBH_HID_GetKeybdInfo
 *         The function return keyboard information.
 * @param  phost: Host handle
 * @retval keyboard information
 */
HID_KEYBD_Info_TypeDef *USBH_HID_GetKeybdInfo(USBH_HandleTypeDef *phost) {
  if (USBH_HID_KeybdDecode(phost) == USBH_OK) {
    return &keybd_info;
  } else {
    return NULL;
  }
}

/**
 * @brief  USBH_HID_KeybdDecode
 *         The function decode keyboard data.
 * @param  phost: Host handle
 * @retval USBH Status
 */
static USBH_StatusTypeDef USBH_HID_KeybdDecode(USBH_HandleTypeDef *phost) {
  uint8_t x;

  HID_HandleTypeDef *HID_Handle =
      (HID_HandleTypeDef *)phost->pActiveClass->pData;

  if ((HID_Handle->length == 0U) || (HID_Handle->fifo.buf == NULL)) {
    return USBH_FAIL;
  }

  /*Fill report */
  if (USBH_HID_FifoRead(&HID_Handle->fifo, &keybd_report_data,
                        HID_Handle->length) == HID_Handle->length) {
    keybd_info.lctrl =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_lctrl, 0U);
    keybd_info.lshift =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_lshift, 0U);
    keybd_info.lalt =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_lalt, 0U);
    keybd_info.lgui =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_lgui, 0U);
    keybd_info.rctrl =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_rctrl, 0U);
    keybd_info.rshift =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_rshift, 0U);
    keybd_info.ralt =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_ralt, 0U);
    keybd_info.rgui =
        (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_rgui, 0U);

    for (x = 0U; x < sizeof(keybd_info.keys); x++) {
      keybd_info.keys[x] =
          (uint8_t)HID_ReadItem((HID_Report_ItemTypedef *)&imp_0_key_array, x);
    }

    return USBH_OK;
  }
  return USBH_FAIL;
}

/**
 * @brief  USBH_HID_GetASCIICode
 *         The function decode keyboard data into ASCII characters.
 * @param  phost: Host handle
 * @param  info: Keyboard information
 * @retval ASCII code
 */
uint8_t USBH_HID_GetASCIICode(
    HID_KEYBD_Info_TypeDef *info) // Baseus presenter pseudocodes
{
  uint8_t output;

  if ((info->lctrl == 1U) && (info->keys[1] == 78U)) { // Forward
    output = '>';
  } else if ((info->lctrl == 1U) && (info->keys[1] == 75U)) { // Backward
    output = '<';
    } else if ((info->lctrl == 1U) && (info->keys[1] == 43U)) { // Home
    output = 'H';
  } else {
    output = '\0';
  }
  return output;
}
