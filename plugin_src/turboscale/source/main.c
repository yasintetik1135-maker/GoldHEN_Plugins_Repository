#include <stdio.h>
#include <stdint.h>
#include "plugin_common.h"

#define PLUGIN_NAME "turboscale"

attr_public const char *g_pluginName = PLUGIN_NAME;
attr_public const char *g_pluginDesc = "TurboScale Core";
attr_public const char *g_pluginAuth = "TurboScale Team";
attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    final_printf("[TurboScale] Core started!\n");
    NotifyStatic(TEX_ICON_SYSTEM, "TurboScale Core loaded!");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    final_printf("[TurboScale] Core stopped!\n");
    NotifyStatic(TEX_ICON_SYSTEM, "TurboScale Core unloaded!");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    return 0;
}
