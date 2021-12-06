# # Script will send serial data to the ardunio, causing it to trigger the feeding
# Copy of this added to /Applications/Splunk/bin/scripts and added as a trigger action (Trigger Fish Feeding)
from __future__ import print_function
import serial
import time

class AutoFeed:
    def __init__(self):
        self.arduino = serial.Serial(port='/dev/cu.usbserial-14510', baudrate=9600)

    def write_read(self, x):
        self.arduino.write(bytes(x, 'utf-8'))
        time.sleep(0.05)
        data = self.arduino.readline()
        return data

    def trigger_feed(self):
        trigger = 0
        while True:
            value = write_read('1')
            time.sleep(2)
            trigger += 1
            if trigger == 3:
                break


if __name__ == "__main__":
    AutoFeed().trigger_feed()