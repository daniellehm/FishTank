import serial
import matplotlib.pyplot as plt
import threading
import random
import enum
import time

from GoogleNotif import GmailAlert

ser = serial.Serial('/dev/cu.usbserial-14510')
ser.flushInput()

class BirthdayCardTrigger:
    def __init__(self):
        # Notifier
        self.mailer = GmailAlert()
        self.alertSent = False
        self.alertTime = 0
        self.alertLimit = 10        # Max one alert every 30 s 

        # Serial thread config
        self.serial_thread = threading.Thread(target=self.serial_listener)
        self.serial_thread.daemon = True  
        self.serial_thread.run()

    def serial_listener(self):
        # Read in the sensor data 
        while True:
            try:
                decoded_data = ser.readline().decode("utf-8")
                decoded_data = decoded_data.rstrip("\n")
                decoded_data = decoded_data.rstrip("\r")  
        
                if decoded_data == "E":
                    self.send_birthday_card()
            except:
                print("No data")

    def send_birthday_card(self):
        try:
            if time.time() - self.alertTime > self.alertLimit :
                self.alertTime = time.time()
                print("BIRTHDAY CARD Triggered")

                # Send an email
                subject = "BIRTHDAY SURPIRSE"
                message = "Happy Birthday to my dearest fishy friend! I hope you have an amazing day"
                service = self.mailer.gmail_authenticate()
                self.mailer.send_message(service, subject, message)
        except:
            print("ERROR: Failed to send card")


if __name__ == '__main__':
    card = BirthdayCardTrigger()
