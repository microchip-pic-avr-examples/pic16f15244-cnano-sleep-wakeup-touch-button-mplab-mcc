<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Sleep Wake Up Touch Button Implementation Using PIC16F15244 Microcontroller

## Introduction

The modern electronic devices have been equipped with intuitive capacitive touch interface for the users to interact with and operate these devices, as the touch interface is durable, flexible to design, aesthetically appealing and offers a pleasurable experience to the users. For example; the white goods that is home appliances such as cooktops, coffee makers, washing machines, tumble driers, dishwashers, refrigerators, freezers, microwave ovens, and water purifiers, etc.. These devices are designed in such a way that they go into Standby mode when the device is not used for some time. Thereby, average power consumption of the device will be minimum. Such devices require Sleep Wake-up functionality to bring the device into Active mode whenever a user activity is reported on it. These devices also require periodic self-test mechanism for verifying the tasks such as proper functioning of the system, working of various sensors interfaced to it, keep tracking of inventory availability, etc., depending on the type of device.

This code example demonstrates the usage of the PIC16F15244 microcontroller as client device in a system where it generates trigger pulses through GPIO to wake up the host microcontroller from Sleep. Also, the code example has the provision to dynamically configure the system Sleep period through the UART interface. The client device generates trigger pulses either to a valid finger touch event on the configured touch button or to wake up the host microcontroller from Sleep when the sleep period has elapsed.

The PIC18F47Q10 functions as a host and is required for the implementation of this code example.

<p align="left">
  <img width=600 height=auto src="images/blk_diag.png">
  <br>Figure 1: System Block Diagram<br>
</p>

## Related Documentation 

- [PIC16F15244 Product Page](https://www.microchip.com/wwwproducts/en/PIC16F15244)
- [PIC16F15244 Code Examples on GitHub](https://github.com/microchip-pic-avr-examples?q=pic16f152&type=all&language=&sort=)
- [PIC16F152xx MCU Family Video](https://youtu.be/nHLv3Th-o-s)
- [PIC16F152xx MCU Product Family Page](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/8-bit-mcus/pic-mcus/pic16f15244)

## Description

In this code example, the PIC16F15244 microcontroller is the client of the system and it is interfaced with the QT7 Xplained Pro extension kit, to facilitate the capacitive touch button sensor required in the application. The mTouch™ library running on the PIC16F15244 microcontroller enables the button feature implementation of the capacitive touch. The PIC18F47Q10 microcontroller is the host of the system and communicates with the client over the UART interface.

Before entering SLEEP, the host device sends sleep period details to the client over the UART interface. So, the client device monitors Sleep duration and provides a trigger pulse through GPIO to wake up the host from Sleep when sleep period has elapsed. Upon wake up from Sleep, the host device blinks the on-board LED, performs intended activities, and then enters SLEEP after the inactivity period has been triggered.

The mTouch™ library running on the client microcontroller periodically scans the configured touch button. If there is no activity on the touch button, the client goes to Sleep. If a valid touch event is reported on the touch button, the client generates a trigger pulse to the host device through a GPIO and then goes to Sleep. Additionally, the client monitors the sleep duration of the host device and if it receives the sleep period details from the host over the UART interface. It generates a trigger pulse once the sleep period has elapsed and wakes up the host from sleep.

## Application Firmware

This example is supplemented with two standalone firmware named host firmware and client firmware.

The host firmware communicates with the client firmware using the EUSART giving details of the sleep duration (15 seconds in this demo). After confirming that the transmission is completed, it enters Sleep mode. As and when the host device receives the wake-up pulse from the client, it wakes up from the sleep mode, performs the activities and enters Sleep mode again.

The client firmware uses Timer1 for scanning the touch button, periodic Reset, and active period flags. It is mainly divided into three sections: The first section is comprised of periodical scans of  the capacitive touch button using the mTouch™ library for detecting a valid finger touch events reported on it. In the second section, the client generates a trigger pulse (to the host device) indicating a valid finger touch event to wake up the Host from Sleep. The last section consists of monitoring the sleep period of the host that is received from the host through the UART interface received via EUSART from the host device. It sets up the Period Reset flag and monitors it for the specified duration. As and when the time has elapsed, it sends the wake-up signal to the host device.

## Software  Tools

* [MPLAB® X IDE v6.30.0](https://www.microchip.com/mplab/mplab-x-ide) or newer
* [XC8 Compiler v3.0.0](https://www.microchip.com/mplab/compilers) or newer
* [Microchip PIC18F-Q Series Device Support Pack v1.29.481](https://packs.download.microchip.com/#collapse-Microchip-PIC18F-Q-DFP-pdsc) or newer
* [Microchip PIC16F1xxxx Series Device Support Pack v1.29.444](https://packs.download.microchip.com/Microchip.PIC16F1xxxx_DFP.1.27.418.atpack) or newer
* [Microchip Code Configurator v5.6.4](https://www.microchip.com/mplab/mplab-code-configurator) or newer

**Note:** For running the demo, the installed tool versions must be the same or later. This example is not tested with previous versions.

## Hardware Used

* [PIC16F15244 Curiosity Nano](https://www.microchip.com/en-us/product/PIC16F15244)
* [PIC18F47Q10 Curiosity Nano](https://www.microchip.com/Developmenttools/ProductDetails/DM182029)
* [Curiosity Nano Base for Click boards™](https://www.microchip.com/developmenttools/ProductDetails/AC164162)
* [Curiosity Nano Touch Adapter Board](https://www.microchip.com/en-us/development-tool/AC80T88A)
* [QT7 Xplained Pro Extension Board](https://www.microchip.com/en-us/development-tool/ATQT7-XPRO)

## Hardware Setup

The PIC16F15244 Curiosity Nano Evaluation kit along with the PIC18F47Q10 Curiosity Nano Evaluation kit, QT7 Xplained Pro Extension kit, Curiosity Touch Adapter board, and Curiosity Nano Base for Click boards is used to set up client and host devices. The following figure shows the hardware set up of the application and interconnections between the host and client boards. Refer to the hardware connection details table for more information.

<p align="left">
  <img width=600 height=auto src="images/setup_host.png">
  <br>Figure 2: Hardware Setup (Host)<br>
</p>

<p align="left">
  <img width=600 height=auto src="images/setup_client.png">
  <br>Figure 3: Hardware Setup (Client)<br>
</p>

## Hardware Connections

Host MCU connection details are mentioned below:

|Sr. No| MCU Pin #|Signal Name|Signal Description |IN/OUT|  
|:---------:|:----------:|:----------:|:----------:|:----------:|
| 1 | RA6 | GPIO | Pulse Signal I/P (Interrupt) | OUT |
| 2 | RD0 | EUSART | Transmit| OUT |
| 3 | RD1 | EUSART | Receive | IN |
| 4 | RE0 | GPIO | LED on PIC18F47Q10 Curiosity Nano board | OUT |

Client MCU connection details are mentioned below:

|Sr. No| MCU Pin #|Signal Name|Signal Description |IN/OUT|  
|:---------:|:----------:|:----------:|:----------:|:----------:|
| 1 | RA2 | GPIO | LED on PIC16F15244 Curiosity Nano board | OUT |
| 2 | RA4 | GPIO | Touch Button | IN |
| 3 | RA5 | GPIO | QT7 LED | OUT |
| 4 | RC0 | EUSART | Transmit | OUT |
| 5 | RC1 | EUSART | Receive | IN |
| 6 | RC3 | GPIO| Pulse Signal O/P to host| OUT |

Three wire connections: The host Tx-Rx Pins connected to the Client Rx-Tx pins, including the pulse signal input and output pins, respectively.

|Sr. No| MCU Client Pin |MCU Host Pin | 
|:---------:|:----------:|:----------:|
| 1 | RC0 (Tx) | RD1 (Rx)| EUSART |
| 2 | RC1 (Rx) | RD0 (Tx) | EUSART |
| 3 | RC3 | RA6 | Interrupt |

## Demo Operation

* Connect the hardware as shown in the Hardware Setup section and power up the host and client boards using a micro-USB cable 
* Load the host application firmware to the PIC18F47Q10 Curiosity Nano board which is connected to the client device through the EUSART and GPIO interfaces
* Load the client application firmware to the PIC16F15244 Curiosity Nano board interfaced with the QT7 Xplained Pro
* On powering-on, the host MCU sends the periodic reset time to the client device over UART and enters Sleep mode
* If the periodic wake-up period has elapsed, then the client sends a wake-up signal to the host device
* In addition to these steps, the client checks for a user touch; if a touch is detected, a wake-up pulse is sent to the host device and the client transitions to Sleep mode

## Setup
All peripheral and clock configurations for this example are generated using MPLAB® Code Configurator (MCC) and MPLAB X IDE for the PIC16F15244 and PIC18F47Q10 microcontrollers. The peripheral configuration is as per the table below.

|Sr. No.| Peripheral | Configuration | Usage |
|--|--|--|--|
| 1 | Clock Control (Host) |Clock Source - HFINTOSC<br>Frequency - 16 MHz<br>Divider - 1<br>| System Clock for host device |
| 2 | Clock Control (Client) |Clock Source - HFINTOSC<br>Frequency - 16 MHz<br>Divider - 1<br>| System Clock for client device |
| 3 | EUSART (For host & client) |Enable - EUSART <br>Enable - Transmit, Receive <br>Baud Rate - 115200<br>Transmission Bits - 8 bits<br>|Used for sending and receiving data from terminal |
| 4 | Timer2 (Client) | Clock Source - LFINTOSC <br>Prescaler - 1:1 <br> Timer Period - 20 ms <br>Enable Interrupt<br>| For the ATQT7-XPRO scanning as well as for the waking it up after fixed duration|
| 5 | Touch Library (Client) |Acquisition Time - 4 <br>Pre-Charge Time - 4 <br>Oversample - 16 <br>Threshold - 100<br>Deviation Scaling - 1<br> | For Touch Sensing|

## Conclusion

Many electronic devices require a button to enter Active state from a Standby or Sleep mode. Also, these devices require a periodic wake-up event for performing periodic self-test and other activities, depending on Device type. This code example demonstrates how the above activities can be offloaded by the host Microcontroller to the PIC16F15244 microcontroller-based client and how lower power consumption can be achieved.