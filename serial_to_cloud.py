import serial
import firebase_admin

from firebase_admin import credentials
from firebase_admin import db

cred = credentials.Certificate("firebase/firebase_key.json")

firebase_admin.initialize_app(cred, {
    'databaseURL': 'YOUR_FIREBASE_DATABASE_URL'
})

arduino1 = serial.Serial('COM3',9600)
arduino2 = serial.Serial('COM4',9600)

while True:

    security_data = arduino1.readline().decode().strip()
    farm_data = arduino2.readline().decode().strip()

    security_split = security_data.split(',')
    farm_split = farm_data.split(',')

    status = security_split[0]
    ultra1 = security_split[1]
    ultra2 = security_split[2]

    soil = farm_split[0]
    water = farm_split[1]

    data = {
        'status': status,
        'ultrasonic1': ultra1,
        'ultrasonic2': ultra2,
        'soil': soil,
        'water': water
    }

    db.reference('smartfarm').set(data)

    print(data)
