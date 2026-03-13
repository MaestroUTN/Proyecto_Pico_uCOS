cmake_minimum_required(VERSION 3.13)

# Forzar el uso de Ninja y las herramientas de la Pico
set(CMAKE_GENERATOR "Ninja" CACHE INTERNAL "" FORCE)

# Ruta al compilador (Toolchain) - AJUSTA SI LA CARPETA TIENE OTRO NOMBRE
set(PICO_TOOLCHAIN_PATH "C:/Users/Edgar/.pico-sdk/toolchain/14_2_Rel1/bin")

# Establece la ruta al SDK que la extensión descargó
set(PICO_SDK_PATH "C:/Users/Edgar/.pico-sdk/sdk/2.2.0")

# Inicializar el SDK de la Raspberry Pi Pico
include(pico_sdk_import.cmake)

project(Pico_uCOS_Project C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(${PROJECT_NAME}
    src/main.cpp
)

# 1. RUTAS DE INCLUSIÓN (Donde están los archivos .h)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    # uC-CPU
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-CPU
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-CPU/ARM-Cortex-M/ARMv6-M/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-CPU/ARM-Cortex-M/ARMv6-M/GNU
    # uC-LIB
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-LIB
    # uC-OS3
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-OS3/Source
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-OS3/Ports/ARM-Cortex-M/ARMv6-M/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/uC-OS3/Ports/ARM-Cortex-M/ARMv6-M/GNU
)

# 2. ARCHIVOS FUENTE (Todos los .c y .S que descargaste)
target_sources(${PROJECT_NAME} PRIVATE
    # uC-CPU
    lib/uC-CPU/cpu_core.c
    lib/uC-CPU/ARM-Cortex-M/ARMv6-M/cpu_c.c
    lib/uC-CPU/ARM-Cortex-M/ARMv6-M/GNU/cpu_a.S
    # uC-LIB
    lib/uC-LIB/lib_mem.c
    lib/uC-LIB/lib_ascii.c
    lib/uC-LIB/lib_math.c
    
    # uC-OS3
    lib/uC-OS3/Source/os_core.c
    lib/uC-OS3/Source/os_task.c
    lib/uC-OS3/Source/os_sem.c
    lib/uC-OS3/Source/os_prio.c
    lib/uC-OS3/Source/os_time.c
    lib/uC-OS3/Source/os_tick.c
    lib/uC-OS3/Source/os_var.c
    lib/uC-OS3/Ports/ARM-Cortex-M/ARMv6-M/os_cpu_c.c
    lib/uC-OS3/Ports/ARM-Cortex-M/ARMv6-M/GNU/os_cpu_a.S
    lib/uC-OS3/Source/os_flag.c
    lib/uC-OS3/Source/os_msg.c
)

# 3. LIBRERÍAS DEL SDK DE LA PICO
target_link_libraries(${PROJECT_NAME} 
    pico_stdlib 
    hardware_uart 
    hardware_gpio
)

# Habilitar salida USB (para ver datos del GPS/DHT11 en consola)
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

# Generar archivos finales (hex, bin, uf2)
pico_add_extra_outputs(${PROJECT_NAME})
