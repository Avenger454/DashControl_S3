if(DASH_CONTROL_CAN_BENCH)
    set(CAN_SRCS "control_can.c")
    set(CAN_REQS esp_driver_twai)
endif()

set(TOUCH_SOURCE "Touch_Driver/GT911.c")
if(DASH_CONTROL_CST820)
    set(TOUCH_SOURCE "cst820.c")
endif()

idf_component_register(
    SRCS
            "main.c"
            ${CAN_SRCS}
            "EXIO/TCA9554PWR.c"
            "LCD_Driver/ST7701S.c"
            ${TOUCH_SOURCE}
            "Touch_Driver/esp_lcd_touch/esp_lcd_touch.c"
            "LVGL_Driver/LVGL_Driver.c"
            "I2C_Driver/I2C_Driver.c"
            "Buzzer/Buzzer.c"                             
            "ui/ui.c"
            "ui/screens/ui_Screen1.c"
            "ui/fonts/Doto_Extra_Bold_84.c"
            "ui/fonts/Schoolbell_24.c"
            "ui/images/ui_black_boot_png.c"
            "ui/boot/boot_screen.c"

      INCLUDE_DIRS 
            "./EXIO"
            "./LCD_Driver"
            "./Touch_Driver" 
            "./Touch_Driver/esp_lcd_touch"  
            "./LVGL_Driver"
            "./I2C_Driver"
            "./Buzzer"
            "./ui"
            "."

    REQUIRES
            driver
            esp_timer
            esp_lcd
            freertos
            lvgl
            ${CAN_REQS}
)

if(DASH_CONTROL_CAN_BENCH)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE DASH_CONTROL_CAN_BENCH=1)
endif()

if(DASH_CONTROL_LCD_21)
    set_property(SOURCE "LCD_Driver/ST7701S.c" APPEND PROPERTY COMPILE_DEFINITIONS DASH_CONTROL_LCD_21=1)
endif()
