# Bateau à foils modulable (RC & Asservissement actif)

Conception et fabrication intégrale d'un bateau radiocommandé motorisé équipé de **foils actifs stabilisés en temps réel** (projet d'ingénierie — Polytech Tours, réalisé en binôme avec Raphaël Navarro).

## Aperçu

![Prototype final assemblé](docs/bateau-prototype.jpg)
![Étude CFD hydrodynamique](docs/bateau-cfd.jpg)

## Points clés techniques

- **Mécanique, CAO & CFD** : modélisation 3D de la coque (475 × 275 × 225 mm) et des foils en arc de cercle sous **Fusion 360**, études **CFD** (portance, traînée, couche limite et vortex — rendement optimal à 10°), prototypage PLA puis impression finale en **résine SLA**.
- **Estimation d'attitude (Filtre de Kalman)** : fusion des mesures d'un capteur inertiel triaxial **MPU-9250** (I2C) sur **Arduino UNO** pour corriger à la fois la dérive du gyroscope et les vibrations moteur sur l'accéléromètre.
- **Asservissement actif des foils** : pilotage PWM milliseconde des deux servomoteurs avant (Hitec HS-5585, 17 kg·cm) en tangage et roulis, avec réglages dynamiques `trim` et `alpha` (stabilisé à `alpha = 0.15` lors des essais en lac).
- **Commutation matérielle & Bluetooth HC-05** : circuit soudé à **transistors NPN et diodes Schottky** permettant de basculer sans conflit entre pilotage manuel radiocommandé et stabilisation autonome depuis une application mobile Bluetooth (`run;`, `pidrun;`, `calib;`, `trim:val;`, `alpha:val;`, `servo:angle;`).

## Structure du dépôt

- `firmware/` — code embarqué principal Arduino UNO (`main.ino`, `capteur_gyro`, `servoControl`, `com`)
- `prototypes/` — bancs de tests unitaires (Bluetooth, accéléromètre, servomoteurs)
- `tools/Affichage_carte.py` — visualisation 3D temps réel de l'orientation via port série (VPython)
- `cad_stl/` — pièces 3D d'intégration électronique (`.stl`)
- `docs/Rapport_Projet_Bateau_Foils.pdf` — rapport technique complet (conception, CFD, électronique et essais en lac)
