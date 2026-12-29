GO_EASY_ON_ME = 1
DEBUG = 0
FINALPACKAGE = 1

THEOS_DEVICE_IP = idevice

THEOS_DEVICE_IP = 127.0.0.1 -p 2222

THEOS_PACKAGE_SCHEME = rootless

TARGET := iphone:clang:latest:7.0
ARCHS = arm64

include $(THEOS)/makefiles/common.mk

TOOL_NAME = mbufKernelRW-iOS

mbufKernelRW-iOS_FILES = main.m krw.c offsets.c kutils.c translation.c
mbufKernelRW-iOS_CFLAGS = -fobjc-arc
mbufKernelRW-iOS_CODESIGN_FLAGS = -Sentitlements.plist
mbufKernelRW-iOS_FRAMEWORKS = IOKit
mbufKernelRW-iOS_INSTALL_PATH = /usr/local/bin

include $(THEOS_MAKE_PATH)/tool.mk
