# Links the voice recognition library for the selected board. The Arduino IDE does it
# with "precompiled" and "ldflags" from library.properties, but PlatformIO reads
# library.json instead, which has no such options.
import os

Import("env")

FOLDERS = {
    "nrf52840": "cortex-m4/fpv4-sp-d16-hard",
    "rp2040": "cortex-m0plus",
    "esp32": "esp32",
}

folder = FOLDERS.get(env.BoardConfig().get("build.mcu", ""))
if folder:
    # In the global environment, so the linker gets it after this library. It has its own
    # copy of CDSpotter, and the linker would find that class twice in the opposite order.
    DefaultEnvironment().Append(
        LIBPATH=[os.path.join(os.getcwd(), "src", folder)],
        LIBS=["DSpotterSDK"],
    )
