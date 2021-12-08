import requests
import json
import time

class SplunkMonitoring():
    def __init__(self):
        # Get credentials and details from json file
        f = open('splunk_instance.json')
        data = json.load(f)
        self.token = data['token']
        self.hec_url = data['hec_url']
        self.host = data['host']
        self.index = data['index']
        f.close()

    def send_data(self, event, data):
        headers = {'Authorization': 'Splunk {}'.format(self.token)}

        payload = {
                    "time": int(time.time()),
                    "event": event,
                    "fields" : data,
                    "host" : self.host,
                    "index": self.index
                }

        response = requests.post('{}/services/collector/event'.format(self.hec_url),
                                headers=headers, data=json.dumps(payload), verify=False)
        
        return response.status_code, response.text


if __name__ == '__main__':
    httpSender = SplunkMonitoring()
    light_data = 5
    water_depth_data = 50
    air_temp_data = 27
    air_humidity_data = 60
    ph_data = 7.1
    sound_data = 0
    event = "Fish data update"
    data = {"light_data_test":light_data, "water_depth_test":water_depth_data, "air_temp_test": air_temp_data, "air_humidity_test":air_humidity_data, "sound_data_test": sound_data, "ph_data": ph_data}
    # data = {"feed_trigger_search":0}
    print(httpSender.send_data(event, data))

# https://docs.splunk.com/Documentation/SplunkCloud/8.2.2111/Data/IFXandHEC
# https://docs.splunk.com/Documentation/SplunkCloud/latest/Data/FormateventsforHTTPEventCollector
# https://docs.splunk.com/Documentation/SplunkCloud/latest/Search/Searchindexes
