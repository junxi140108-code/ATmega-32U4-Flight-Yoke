Zh-CN

<<<<<<< HEAD


这是一个基于 ATmega32U4 的飞行摇杆！完全开源，是我用自研 PCB 和旋转电位器制作的波音风格飞行摇杆。

暂无 3D 打印模型。



本项目 PCB 全部元件为 SMD 贴片元件，主控 ATmega32U4，使用 Arduino IDE 烧录固件；Bootloader 为 Caterina ATmega32U4-DFU。

Bootloader 使用 Progisp + USBasp 烧录。



使用方法：

焊好所有元件后，把 USBasp 接在 PCB 上，打开 Progisp，点击右下角 `...` 配置熔丝位。



⚠️ 重要提醒：

USBasp 插在 PCB 上时，\*\*不要同时给 PCB 接上 Type‑C！\*\*

Progisp 左侧状态栏显示 `High` = 由 USBasp 供电烧录；显示 `Low` = 使用 PCB 自身外接供电。



你也可以断开 USBasp 的 5V，改用 Type‑C 供电（这种情况建议把 Progisp 切到 `Low`）。



进入熔丝配置页面，把低位熔丝位全部点为 `1`；全部置 1 后，低位熔丝的值应为 `FF`。



<img width="645" height="391" alt="image" src="https://github.com/user-attachments/assets/7bae113e-d9c6-40c6-866a-e9272fb3129c" />



其他请根据上面图片设置





开源协议：CC-BY



EN



This is a flight joystick based on the ATmega32U4! It is fully open-source, a Boeing-style flight joystick built with my custom PCB and rotary potentiometers.



3D-printable models are not yet available.



All components on this PCB are SMD (Surface-Mounted Devices). The main microcontroller is the ATmega32U4. Firmware is flashed via the Arduino IDE, and the bootloader is Caterina ATmega32U4-DFU.



The bootloader is programmed using Progisp and USBasp.



How to use:

After soldering all components, connect the USBasp to the PCB. Open Progisp and click the `...` button at the bottom right to configure the fuse bits.



⚠️ Warning:

Do NOT connect the Type-C cable to the PCB while the USBasp is attached!

If the vertical indicator bar on the left side of Progisp shows `High`, power for programming comes from the USBasp. If it shows `Low`, the PCB uses its own external power supply.



Alternatively, you can physically disconnect the 5 V line from the USBasp and power the board through Type-C. In this case, it is still recommended to set Progisp to `Low`.



In the fuse configuration window, set all low fuse bits to `1` (left-click each bit). When all low fuse bits are `1`, the low fuse value will be `FF`.



<img width="645" height="391" alt="Progisp fuse setting" src="https://github.com/user-attachments/assets/7bae113e-d9c6-40c6-866a-e9272fb3129c" />



Configure the remaining fuse parameters according to the image above.



License: CC-BY



=======
这是一个基于 ATmega32U4 的飞行摇杆！完全开源，是我用自研 PCB 和旋转电位器制作的波音风格飞行摇杆。
暂无 3D 打印模型。

本项目 PCB 全部元件为 SMD 贴片元件，主控 ATmega32U4，使用 Arduino IDE 烧录固件；Bootloader 为 Caterina ATmega32U4-DFU。
Bootloader 使用 Progisp + USBasp 烧录。

使用方法：
焊好所有元件后，把 USBasp 接在 PCB 上，打开 Progisp，点击右下角 `...` 配置熔丝位。

⚠️ 重要提醒：
USBasp 插在 PCB 上时，**不要同时给 PCB 接上 Type‑C！**
Progisp 左侧状态栏显示 `High` = 由 USBasp 供电烧录；显示 `Low` = 使用 PCB 自身外接供电。

你也可以断开 USBasp 的 5V，改用 Type‑C 供电（这种情况建议把 Progisp 切到 `Low`）。

进入熔丝配置页面，把低位熔丝位全部点为 `1`；全部置 1 后，低位熔丝的值应为 `FF`。

<img width="645" height="391" alt="image" src="https://github.com/user-attachments/assets/7bae113e-d9c6-40c6-866a-e9272fb3129c" />

其他请根据上面图片设置


开源协议：CC-BY

EN

This is a flight joystick based on the ATmega32U4! It is fully open-source, a Boeing-style flight joystick built with my custom PCB and rotary potentiometers.

3D-printable models are not yet available.

All components on this PCB are SMD (Surface-Mounted Devices). The main microcontroller is the ATmega32U4. Firmware is flashed via the Arduino IDE, and the bootloader is Caterina ATmega32U4-DFU.

The bootloader is programmed using Progisp and USBasp.

How to use:
After soldering all components, connect the USBasp to the PCB. Open Progisp and click the `...` button at the bottom right to configure the fuse bits.

⚠️ Warning:
Do NOT connect the Type-C cable to the PCB while the USBasp is attached!
If the vertical indicator bar on the left side of Progisp shows `High`, power for programming comes from the USBasp. If it shows `Low`, the PCB uses its own external power supply.

Alternatively, you can physically disconnect the 5 V line from the USBasp and power the board through Type-C. In this case, it is still recommended to set Progisp to `Low`.

In the fuse configuration window, set all low fuse bits to `1` (left-click each bit). When all low fuse bits are `1`, the low fuse value will be `FF`.

<img width="645" height="391" alt="Progisp fuse setting" src="https://github.com/user-attachments/assets/7bae113e-d9c6-40c6-866a-e9272fb3129c" />

Configure the remaining fuse parameters according to the image above.

License: CC-BY
>>>>>>> e909039d07b857ddcf620739eb61ae04ac562274
