# Autor: Robin Stumberger
# Project: controller test
# Version: 4
# Date of Changes: 18.11.2024

# Pygame
# https://www.pygame.org/docs/
# https://www.pygame.org/wiki/GettingStarted#Windows%20installation
# https://www.pygame.org/docs/ref/joystick.html


# ------------------- Info -------------------
# max 4 controller können eingelesen werden
# die controller müssen verbunden sein mit dem PI, erst dann darf gestartet werden
# aktuell ist die zuteilung der controller zu den autos random
# Die controller daten werden in einer List geseichert *controller_data*
# ein controller erhält immer zwei stellen linker joystick lenken (x-Achse) rechter joystick gas (y-Achse)



# -------------------Notiz-------------------
# get.axis() ist anders bei Rpi und PC daheim
# könnte an pygame Version liegen
#

# imports
import pygame
import time

# Pygame initialisieren
pygame.init()
pygame.joystick.init()

# Variablen        id pedals steering
controller_data = [0,   0,      0,       1, 0, 0, 2, 0, 0, 3, 0, 0]


# Anzahl der Controller
anz_controller = pygame.joystick.get_count()
id_controller = []

# Controller einlesen
for i in range(anz_controller):
    joystick = pygame.joystick.Joystick(i)
    joystick.init()
    id_controller.append(joystick)

# Test der controller id
#for i in range(anz_controller):
#    print({id_controller[i]})

# Hauptschleife
running = True
while running:
    # Abbruch Bedingung, wird für manche Aktionen bezüglih event typ pygame benötigt
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Controller-Daten auslesen und speichern
    cnt = 0
    for i in range(anz_controller):
        controller_data[cnt+1] =  id_controller[i].get_axis(0)
        controller_data[cnt+2] =  id_controller[i].get_axis(4)
        cnt+=3

    # Testausgabe ob Daten richtig gespeichert werden 
    print("new data")
    cnt1 = 0
    for i in range(anz_controller):
        print(f"Controller {i+1}: x-Achse links: {controller_data[cnt1+1]} und y-Achse rechts: {controller_data[cnt1+2]}")
        cnt1+=3

    time.sleep(2)
    
pygame.quit()
