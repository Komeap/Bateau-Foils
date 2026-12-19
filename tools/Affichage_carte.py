import serial
import time
from vpython import *

'''
# Initialiser le port série
ser = serial.Serial('COM8', 115200)  # Changez le port selon votre configuration
time.sleep(2)  # Laisser le temps à l'Arduino de démarrer

# Créer une fenêtre 3D avec un rectangle
scene = canvas(title='Visualisation de l\'orientation', width=600, height=400)

# Créer un rectangle 3D
rect = box(pos=vector(0, 0, 0), length=1, height=0.2, width=0.1, color=color.red)

# Boucle pour recevoir et afficher les données de l'Arduino
while True:
    # Lire les données envoyées par l'Arduino
    if ser.in_waiting > 0:
        data = ser.readline().decode('utf-8').strip()
        print(data)  # Afficher les données dans la console

        # Essayer de lire les angles pitch et roll
        try:
            if 'Roll' in data and 'Pitch' in data:
                # Extraire les valeurs de Roll et Pitch
                roll = float(data.split(',')[0].split(':')[1].strip())
                pitch = float(data.split(',')[1].split(':')[1].strip())

                # Mettre à jour l'orientation du rectangle
                rect.rotate(angle=roll * pi / 180, axis=vector(1, 0, 0))  # Rotation autour de l'axe X
                rect.rotate(angle=pitch * pi / 180, axis=vector(0, 1, 0))  # Rotation autour de l'axe Y

        except ValueError:
            pass  # Si les données ne sont pas valides, on les ignore
    time.sleep(0.05)  # Attendre un peu avant de lire à nouveau
'''
ser = serial.Serial('COM8', 115200)

#scene = canvas(title="Rotation du rectangle", width=600, height=400)

#rect = box(pos=vector(0, 0, 0), length=1, height=0.2, width=0.1, color=color.red)


while True:
    #rate(60)
    #rect.rotate(angle=0.01, axis=vector(0, 1, 0))
    #rect.rotate(angle=0.01, axis=vector(1, 0, 0))

    if ser.in_waiting > 0:
        data = ser.readline().decode('utf-8').strip()
        print(data)  # Afficher les données dans la console

        # Essayer de lire les angles pitch et roll
        try:
            if 'Roll' in data and 'Pitch' in data:
                # Extraire les valeurs de Roll et Pitch
                roll = float(data.split(',')[0].split(':')[1].strip())
                pitch = float(data.split(',')[1].split(':')[1].strip())

        except ValueError:
            print("les valeurs ne sont pas lue")
            pass  
    time.sleep(0.05)  # Attendre un peu avant de lire à nouveau