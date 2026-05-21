import serial
import time
import csv

# 🔧 CONFIGURATION
PORT = 'COM9'       # ⚠️ adapte
BAUD = 250000
FILENAME = 'data.csv'

PERIOD_MS = 10     # ✅ période fixe (100 ms → 10 Hz)
PERIOD = PERIOD_MS / 1000  # en secondes

# Connexion série
ser = serial.Serial(PORT, BAUD, timeout=1)

# stabilisation port
time.sleep(2)

# timing
next_time = time.perf_counter()

# compteur
count = 0

# fichier CSV
with open(FILENAME, mode='w', newline='') as file:
    writer = csv.writer(file)

    # ✅ en-têtes
    writer.writerow([
        "Mesure",
        "Temps(ms)",
        "Accel_X", "Accel_Y", "Accel_Z",
        "Gyro_X", "Gyro_Y", "Gyro_Z",
        "Mag_X", "Mag_Y", "Mag_Z"
    ])

    print("Enregistrement en cours... (Ctrl+C pour arrêter)")

    try:
        while True:
            # ✅ gestion cadence
            now = time.perf_counter()
            sleep_time = next_time - now
            if sleep_time > 0:
                time.sleep(sleep_time)

            next_time += PERIOD

            # ✅ lecture série
            line = ser.readline().decode('utf-8').strip()

            if line:
                try:
                    values = list(map(float, line.split(",")))

                    # ✅ temps parfaitement régulier
                    current_time = count * PERIOD_MS

                    # ✅ écriture CSV
                    writer.writerow([count, current_time] + values)

                    count += 1

                except:
                    print("Erreur parsing:", line)

    except KeyboardInterrupt:
        print("Arrêt enregistrement")

ser.close()