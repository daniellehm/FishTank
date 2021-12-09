import serial
import matplotlib.pyplot as plt
import threading
import random
import enum
import time
from scipy.misc import electrocardiogram
from scipy.signal import find_peaks

from GoogleNotif import GmailAlert
from SplunkSender import SplunkSender

ser = serial.Serial('/dev/cu.usbserial-14110')
ser.flushInput()

class SensorDataType(enum.Enum):
    Temperature = "T"
    Humidity = "H"
    WaterLevel = "W"
    LightLevel = "L"
    SoundLevel = "S"
    phLevel = "P"

class WaterSensorMonitor:
    def __init__(self):
        # Sensor data
        self.currentDataType = SensorDataType.Temperature
        self.tempTracker = []
        self.humidityTracker = []
        self.waterLevelTracker = []
        self.soundLevelTracker = []
        self.phLevelTracker = []
        self.lightLevel = 50

        # Plotting config
        self.figure, self.axis = plt.subplots(6, 1)
        self.figure.tight_layout()
        self.axis[0].set_title("Humidity (%)")
        self.axis[1].set_title("Temperature (oC)")
        self.axis[2].set_title("Water level (%)")
        self.axis[2].set_ylim([0,100])
        self.axis[3].set_title("Light Level(%)")
        self.axis[4].set_title("Sound Level")
        self.axis[4].set_ylim([0,500])
        self.axis[5].set_title("pH")
        plt.ion()
        plt.show()

        # Notifier
        self.mailer = GmailAlert()
        self.alertSent = False
        self.alertTime = 0
        self.alertLimit = 40        # Max one alert every  x ms
        self.lightThreshold = 20    # Want to notify when light below x%
        self.soundPointLimit = 50   # Want to analyse last x points
        self.soundPeakThreshold = 4 # The amount of peaks required to notify

        # Splunk monitoring
        self.splunkMonitor = SplunkSender()
        self.splunkTime = 0
        self.splunkLimit = 5       # Maximum update time of 20 seconds        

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
                elif decoded_data == SensorDataType.SoundLevel.value:
                    self.currentDataType = SensorDataType.SoundLevel
                elif decoded_data == SensorDataType.phLevel.value:
                    self.currentDataType = SensorDataType.phLevel
                # Save the data value 
                else:
                    if self.currentDataType == SensorDataType.Temperature:
                        self.tempTracker.append(float(decoded_data))
                    elif self.currentDataType == SensorDataType.Humidity:
                        self.humidityTracker.append(float(decoded_data))
                    elif self.currentDataType == SensorDataType.WaterLevel:
                        self.waterLevelTracker.append(float(decoded_data))
                    elif self.currentDataType == SensorDataType.LightLevel:
                        self.lightLevel = float(decoded_data)
                        self.check_light_level()
                    elif self.currentDataType == SensorDataType.SoundLevel:
                        self.soundLevelTracker.append(float(decoded_data))
                        # self.check_sound_level()
                    elif self.currentDataType == SensorDataType.phLevel:
                        self.phLevelTracker.append(float(decoded_data))
                self.send_data_to_splunk()
            except:
                print("No data")

    def send_data_to_splunk(self):
        try:
            # Only send the notif if below threshold and if no notif sent in last few minutes
            if time.time() - self.splunkTime > self.splunkLimit:
                # Reset the time
                self.splunkTime = time.time()

                # Send data to splunk
                event = "Fish data update"
                data = {"light_data_test":self.lightLevel, "water_depth_test":self.waterLevelTracker[-1], "air_temp_test": self.tempTracker[-1], "air_humidity_test":self.humidityTracker[-1], "sound_data_test": self.soundLevelTracker[-1], "ph_data": self.phLevelTracker[-1]}
                print(self.splunkMonitor.send_data(event, data))
        except:
            print("ERROR: Could not update splunk")


    def check_sound_level(self):
        try:
            x = self.soundLevelTracker[-self.soundPointLimit:]
            peaks, _ = find_peaks(x, height=0)
            # Only send the notif if below threshold and if no notif sent in last few minutes
            if time.time() - self.alertTime > self.alertLimit and len(peaks) >= self.soundPeakThreshold:
                # Reset the time
                self.alertTime = time.time()
                print("SOUND ALERT Triggered")

                # Send an email
                subject = "FISHTANK SECURITY ALERT"
                message = "There may be an intruder near your fishtank"
                service = self.mailer.gmail_authenticate()
                self.mailer.send_message(service, subject, message)
        except:
            print("ERROR: Failed to check sound")


    def check_light_level(self):
        try:
            # Only send the notif if below threshold and if no notif sent in last few minutes
            if time.time() - self.alertTime > self.alertLimit and self.lightLevel < self.lightThreshold:
                # Reset the time
                self.alertTime = time.time()
                print("LIGHT ALERT Triggered")

                # Send an email
                subject = "FISHTANK ACTION ALERT"
                message = "Light level is at " + str(self.lightLevel) + "% Turn on fishtank light!"
                service = self.mailer.gmail_authenticate()
                self.mailer.send_message(service, subject, message)
        except:
            print("ERROR:Failed to check light")


    def sensor_plotting(self):
        # Begin thread to constantly get serial data
        self.serial_thread.start()
        print("Threaded Plotting Initiated")
        
        # Continously update graph 
        while True:
            # Plot history of data
            self.axis[0].plot(self.humidityTracker, 'r')
            self.axis[1].plot(self.tempTracker, 'b')
            self.axis[2].plot(self.waterLevelTracker, 'g')
            self.axis[4].plot(self.soundLevelTracker, 'k')
            self.axis[5].plot(self.phLevelTracker, 'r')
            
            # Reset due to styling for bar
            self.axis[3].cla()
            self.axis[3].set_xlim([0,100])
            self.axis[3].set_title("Light Level(%)")
            self.axis[3].barh('Light Level', self.lightLevel, color='lightpink')

            # Show plot again
            plt.pause(0.05)
            plt.show()
        

if __name__ == '__main__':
    monitor = WaterSensorMonitor()
    monitor.sensor_plotting()




