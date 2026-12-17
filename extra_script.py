import os

Import("env")

platform = env.PioPlatform()
package_dir = platform.get_package_dir("framework-stm32cubef1")
freertos_dir = os.path.join(
    package_dir,
    "Middlewares",
    "Third_Party",
    "FreeRTOS",
    "Source",
)

env.Append(
    CPPPATH=[
        os.path.join(freertos_dir, "include"),
        os.path.join(freertos_dir, "portable", "GCC", "ARM_CM3"),
    ]
)

env.BuildSources(
    os.path.join("$BUILD_DIR", "FreeRTOS"),
    freertos_dir,
    "-* +<*.c> +<portable/GCC/ARM_CM3/port.c> +<portable/MemMang/heap_4.c>",
)

env.BuildSources(
    os.path.join("$BUILD_DIR", "decision_logic"),
    os.path.join(env.subst("$PROJECT_DIR"), "lib", "decision_logic"),
    "-* +<decision_logic.cpp>",
)
