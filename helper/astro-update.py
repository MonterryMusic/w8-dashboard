#!/usr/bin/python3

import requests
import json

response = requests.get("http://api.weatherapi.com/v1/astronomy.json?key=91cdbe622ab94b9aa7f185328221707&q=49.022620,12.077636&aqi=no").content

result = json.loads(response)

def convert_to_24h(time):
    temp = ""
    hours = int(time[:2])
    hours += 12
    temp = str(hours) + time[2:]
    return temp


sunrise = result["astronomy"]["astro"]["sunrise"]
sunset = result["astronomy"]["astro"]["sunset"]

f = open("/home/jan/.bin/w8-screen/sun", 'w')
f.write(sunrise[:5] + "\n")
f.write(convert_to_24h((sunset[:5])))
f.close()
