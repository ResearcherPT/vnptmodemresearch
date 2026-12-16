# SPDX-License-Identifier: GPL-2.0-or-later

define Device/vnpt_gw040-ns
  DEVICE_VENDOR := VNPT
  DEVICE_MODEL := iGate GW040-NS
  DEVICE_DTS := en7523-vnpt-gw040ns
  DEVICE_PACKAGES := kmod-mt7915e kmod-mt7916-firmware wpad-openssl luci
endef
TARGET_DEVICES += vnpt_gw040-ns
