#!/usr/bin/python3

import requests
import json
import datetime

current_hour = datetime.datetime.now().hour

response = None

if current_hour > 17:
    response = requests.get("http://api.weatherapi.com/v1/forecast.json?key=91cdbe622ab94b9aa7f185328221707&q=49.022620,12.077636&days=2&aqi=no").content
else:
    response = requests.get("http://api.weatherapi.com/v1/forecast.json?key=91cdbe622ab94b9aa7f185328221707&q=49.022620,12.077636&aqi=no").content

result = json.loads(response)

next_hours =  result["forecast"]["forecastday"][0]["hour"][current_hour + 1:]

f = open("/home/jan/.bin/w8-screen/forecast", 'w')

for h in next_hours:
    temp = h["temp_c"]
    precip = h["precip_mm"]
    f.write(str(precip) + "\n")

if current_hour > 17:
    next_hours = result["forecast"]["forecastday"][1]["hour"][:current_hour - 17]
    for h in next_hours:
        temp = h["temp_c"]
        precip = h["precip_mm"]
        f.write(str(precip) + "\n")

f.close()
