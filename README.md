![Bare PCB](./1.jpeg)
![PCB installed into IC3200](./2.jpeg)

### Schematic
Kicad schematic for a CTCSS encoder to replace or add to an IC3200 which doesn't otherwise have one (Europe or Australian models). 

### Program
Arduino code from -> https://github.com/soligen2010/CTCSS_Tone_Generator
An attempt was made to read the value from the bus, however never finished that software. Currently just fixed at 91.5

Since the micro won't have bootloader or fuses set you'll need to either program the code on using ICSP1 or flash the Arduino boot loader.