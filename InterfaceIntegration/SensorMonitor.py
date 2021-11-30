import serial
import matplotlib.pyplot as plt
import threading
import random
import enum
import time

from GoogleNotif import GmailAlert

ser = serial.Serial('/dev/cu.usbserial-14510')
ser.flushInput()

waterSensorLookUp = [[280, 0],[]]

class SensorDataType(enum.Enum):
    Temperature = "T"
    Humidity = "H"
    WaterLevel = "W"
    LightLevel = "L"

class WaterSensorMonitor:
    def __init__(self):
        # Sensor data
        self.currentDataType = SensorDataType.Temperature
        self.tempTracker = []
        self.humidityTracker = []
        self.waterLevelTracker = []
        self.lightLevel = 50

        # Plotting config
        plt.title("Temperature and Humidity plot")
        self.figure, self.axis = plt.subplots(4, 1)
        self.figure.tight_layout()
        self.axis[0].set_title("Humidity (%)")
        self.axis[1].set_title("Temperature (oC)")
        self.axis[2].set_title("Water level (%)")
        self.axis[2].set_ylim([0,100])
        self.axis[3].set_title("Light Level(%)")
        plt.ion()
        plt.show()

        # Notifier
        self.mailer = GmailAlert()
        self.alertSent = False
        self.alertTime = 0
        self.alertLimit = 10 # max of one alert every three minutes

        # Serial thread config
        self.serial_thread = threading.Thread(target=self.serial_listener)
        self.serial_thread.daemon = True


    def serial_listener(self):
        # Read in the sensor data 
        while True:
            try:
                decoded_data = ser.readline().decode("utf-8")
                decoded_data = decoded_data.rstrip("\n")
                decoded_data = decoded_data.rstrip("\r")  
                # Data comes in with an indicator first to show
                # what the data is i.e. 'T' or 'H' or 'W'       
                if decoded_data == SensorDataType.Temperature.value:
                    self.currentDataType = SensorDataType.Temperature
                elif decoded_data == SensorDataType.Humidity.value:
                    self.currentDataType = SensorDataType.Humidity
                elif decoded_data == SensorDataType.WaterLevel.value:
                    self.currentDataType = SensorDataType.WaterLevel
                elif decoded_data == SensorDataType.LightLevel.value:
                    self.currentDataType = SensorDataType.LightLevel
                # Save the data value 
                else:
                    if self.currentDataType == SensorDataType.Temperature:
                        self.tempTracker.append(float(decoded_data))
                    elif self.currentDataType == SensorDataType.Humidity:
                        self.humidityTracker.append(float(decoded_data))
                    elif self.currentDataType == SensorDataType.WaterLevel:
                        self.waterLevelTracker.append(float(decoded_data))
                    elif self.currentDataType == SensorDataType.LightLevel:
                        try:
                            self.check_light_level()
                        except:
                            print("Could not check light level for notifs")
                        self.lightLevel = float(decoded_data)
            except:
                print("No data")


    def check_light_level(self):
        
        if time.time() - self.alertTime > self.alertLimit and self.lightLevel < 30:
            # Reset the time
            self.alertTime = time.time()
            print("Email triggered")

            # Send an email
            subject = "FISHTANK ALERT"
            message = "Light level is at " + str(self.lightLevel) + "% Turn on fishtank light!"
            service = self.mailer.gmail_authenticate()
            self.mailer.send_message(service, subject, message)


    def sensor_plotting(self):
        # Begin thread to constantly get serial data
        self.serial_thread.start()
        print("Threaded Plotting Initiated")
        
        # Continously update graph 
        while True:
            self.axis[0].plot(self.humidityTracker, 'r')
            self.axis[1].plot(self.tempTracker, 'b')
            self.axis[2].plot(self.waterLevelTracker, 'g')
            self.axis[3].cla()
            self.axis[3].set_ylim([0,100])
            self.axis[3].bar('Light Level', self.lightLevel, color='black')
            plt.pause(0.05)
            plt.show()
        

if __name__ == '__main__':
    monitor = WaterSensorMonitor()
    monitor.sensor_plotting()




