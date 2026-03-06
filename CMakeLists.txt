cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr)
project(my_zephyr_app)
target_sources(app PRIVATE src/main.c)
target_sources(app PRIVATE
  ${ZEPHYR_SEGGER_MODULE_DIR}/SEGGER/SEGGER_RTT_printf.c
)
