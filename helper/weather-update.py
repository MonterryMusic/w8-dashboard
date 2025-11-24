#!/usr/bin/python3

import requests
import json

def handle_package(response):
    result = json.loads(response)
    temp = result["current"]["temp_c"]
    print(temp)
    description = result["current"]["condition"]["text"]
    print(description)
    

try:
    response = requests.get("http://api.weatherapi.com/v1/current.json?key=91cdbe622ab94b9aa7f185328221707&q=49.022620,12.077636&aqi=no").content
    handle_package(response)
except:
    print("-1")
    print("unavailable")

