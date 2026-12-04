# TelecomRMS

### THIS IS THE SETTING UP OF THE ZMPT101B SENSOR(VOLTAGE SENSOR) 

ZMPT101B Calibration Sketch - ESP32- WROOM version
  
The ZMPT101B output is an AC wave sitting on a DC offset. The module biases its output to about 1.65V (half of 3.3V) 
so the AC wave never goes negative, since the ESP32 can't read negative voltages. With no mains, the pin sits at a steady 1.65V.

analogRead converts voltage to a number from 0 to 4095, so 1.65V (half of 3.3V) comes out as about 2048. 
That's the ADC_MIDPOINT.

raw - ADC_MIDPOINT removes the DC offset, leaving a signed number that swings around zero like the real AC wave:



Matches the pin and ADC resolution used in esp32_appliance_monitor.ino

  **WIRING:**
  
    ZMPT101B VCC -> ESP32 3.3V
    
    ZMPT101B GND -> ESP32 GND
    
    ZMPT101B OUT -> ESP32 GPIO34
    

  HOW TO USE:
  
    1. Disconnect mains from the ZMPT101B primary side.
    
    2. Upload this sketch, open Serial Monitor at 115200 baud.
    
    3. Carefully reconnect mains to the ZMPT101B primary side.
    4. Watch "Raw RMS" printed once per second. Power down and adjust
       the onboard pot if it's pinned near 0 or near 2048 (clipping).
    5. With mains connected, measure the real mains voltage with a
       multimeter across the same live/neutral points.
    6. Compute: CALIBRATION_FACTOR = multimeter_voltage / Raw_RMS
    7. Copy that number into ZMPT_CALIBRATION_FACTOR in
       esp32_appliance_monitor.ino

  SAFETY: Never touch the module or mains wiring while powered.
