################################################################################
# \file common.mk
# \brief Settings shared across all projects in PSE84_all.
################################################################################
# SPDX-License-Identifier: Apache-2.0
################################################################################

MTB_TYPE=PROJECT

# Target board/hardware (BSP).
# Local BSP is provided under bsps/TARGET_KIT_PSE84_AI.
TARGET=KIT_PSE84_AI

# Search path for local BSPs
MBSPSEARCH+=$(abspath $(dir $(lastword $(MAKEFILE_LIST))))/bsps

# Toolchain: GCC_ARM (ModusToolbox default), ARM, IAR, LLVM_ARM
TOOLCHAIN=GCC_ARM

# Build configuration: Debug | Release
CONFIG=Debug

# Config file for postbuild sign and merge operations.
COMBINE_SIGN_JSON?=configs/boot_with_extended_boot.json

include ../common_app.mk
