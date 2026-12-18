# STM32 USB Host HID keyboard (Baseus presenter) demo [STM32H755ZI-Q]

Similar story as [here](https://github.com/ufnalski/usb_host_hiro_aero_mouse_h755ziq).

![Baseus presenter in action](/Assets/Images/usb_host_baseus_presenter_in_action.jpg)

# Missing files?
Don't worry. Just open the .ioc file in STM32CubeMX and hit the GENERATE CODE blue bar. Then open the project in STM32CubeIDE for Visual Studio Code and build it.

# Why are volume buttons not working?
A USB keyboard/presenter acts as a composite HID device that pairs a keyboard with a consumer control (multimedia keys).
* [STM32 Tutorial #81 - AMAZING TinyUSB Library (Composite CDC+MSD)](https://www.youtube.com/watch?v=ZywYPsIohcw) (STM32World)
* [STM32 USB Composite Device (CDC + HID) | Virtual COM Port + HID on One USB](https://www.youtube.com/watch?v=0lwWwdq1zxk) (ControllersTech)
* [How to implement a USB device composite in STM32H5 microcontrollers](https://community.st.com/stm32-mcus-60/how-to-implement-a-usb-device-composite-in-stm32h5-microcontrollers-138095) (D.Botelho, ST Employee)
* [USBX on STM32C0 in practice - 3 USBX device HID Composite](https://www.youtube.com/watch?v=JKq0oDljklI) (STMicroelectronics - Learning)

# BOM (partial)
* [Baseus Orange Dot presenter](https://pl.baseus.com/products/wskaznik-laserowy-baseus-orange-dot-bezprzewodowy-do-prezentacji-szary-bez-baterii) (Baseus)

# Related project(s)
* [USB Device HID Consumer Control (multimedia keys) demo](https://github.com/ufnalski/usb_device_consumer_control_g474re) (0xBU)
* [Pilot multimedialny HID](https://forbot.pl/forum/topic/17844-pilot-multimedialny-hid/) (wiciu15)
* [STM32-USBHID-MultimediaPilot](https://github.com/wiciu15/STM32-USBHID-MultimediaPilot) (Wiktor Burdecki, wiciu15)
* [I-CUBE-USBD-Composite](https://github.com/alambe94/I-CUBE-USBD-Composite) (alambe94)
* [T9_B1_USBComposite](https://gitlab.com/kurs-stm32-dla-pocz-tkuj-cych-g4/modu-9/t9_b1_usbcomposite) (Mateusz Salamon)

# License
Author's code: MIT ([LICENSE](LICENSE)). STM32CubeMX-generated files, HAL and CMSIS: ST and Arm licenses.

# Call to action
Create your own [home laboratory/workshop/garage](http://ufnalski.edu.pl/control_engineering_for_hobbyists/2027_fun_with_electric_motors_and_control_systems/Fun_with_Electric_Motors_and_Control_Systems_2027.pdf)! Get inspired by [ControllersTech](https://www.youtube.com/@ControllersTech), [DroneBot Workshop](https://www.youtube.com/@Dronebotworkshop), [Andreas Spiess](https://www.youtube.com/@AndreasSpiess), [GreatScott!](https://www.youtube.com/@greatscottlab), [bitluni's lab](https://www.youtube.com/@bitluni), [ElectroBOOM](https://www.youtube.com/@ElectroBOOM), [Phil's Lab](https://www.youtube.com/@PhilsLab), [atomic14](https://www.youtube.com/@atomic14), [That Project](https://www.youtube.com/@ThatProject), [Paul McWhorter](https://www.youtube.com/@paulmcwhorter), [Max Imagination](https://www.youtube.com/@MaxImagination), [Nikodem Bartnik](https://www.youtube.com/@nikodembartnik), [Stuff Made Here](https://www.youtube.com/@StuffMadeHere), [Mario's Ideas](https://www.youtube.com/@marios_ideas), [Aaed Musa](https://www.aaedmusa.com/), [Haase Industries](https://www.youtube.com/@h1tec), [Marcin Plaza](https://www.youtube.com/MarcinPlaza), [Predictable Designs with John Teel](https://www.youtube.com/@PredictableDesigns), [Mr Carlson's Lab](https://www.youtube.com/@MrCarlsonsLab), [Piotr Gorecki](https://www.youtube.com/@piotrgorecki_ZE), and many other professionals and professional hobbyists sharing their awesome projects and tutorials! Shout-out/kudos to all of them! Promote [README-driven learning](https://pe.org.pl/wp-content/uploads/2026/06/10_15199_48_2026_06_9.pdf).

> [!WARNING]
> USB Host HID presenter - do try this at home :grey_exclamation:

230+ challenges to start from: [Control Engineering for Hobbyists at the Warsaw University of Technology](http://ufnalski.edu.pl/control_engineering_for_hobbyists/Control_Engineering_for_Hobbyists_list_of_challenges.pdf).

Stay tuned!

0xBU
