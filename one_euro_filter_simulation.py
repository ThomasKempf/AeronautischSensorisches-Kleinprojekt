import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.widgets import TextBox

# ===============================
# One Euro Filter
# ===============================
class OneEuroFilter:
    def __init__(self, dt, mincutoff=0.01, beta=0.4, dcutoff=1.0):
        self.dt = dt
        self.mincutoff = mincutoff
        self.beta = beta
        self.dcutoff = dcutoff
        self.prev = None
        self.prev_d = 0

    def alpha(self, cutoff):
        return 1.0 / (1.0 + 1.0 / (2 * np.pi * cutoff * self.dt))

    def filter(self, x):
        if self.prev is None:
            self.prev = x
            return x

        dx = (x - self.prev) / self.dt
        alpha_d = self.alpha(self.dcutoff)
        dx_hat = alpha_d * dx + (1 - alpha_d) * self.prev_d

        cutoff = self.mincutoff + self.beta * abs(dx_hat)
        alpha = self.alpha(cutoff)

        result = alpha * x + (1 - alpha) * self.prev

        self.prev = result
        self.prev_d = dx_hat
        return result


# ===============================
# Charger CSV
# ===============================
df = pd.read_csv(
    "One euro filter.csv",
    sep=";",        # IMPORTANT
    decimal=","     # IMPORTANT
)

df.columns = df.columns.str.strip()

print("Colonnes détectées :", df.columns)

mag_x = df["Mag_x"].values
mag_y = df["Mag_y"].values

# Calcul du dt à partir du temps (plus précis)
time = df["Temps(ms)"].values / 1000.0
dt = np.mean(np.diff(time))


# ===============================
# Fonction de filtrage
# ===============================
def apply_filter(data, mincutoff, beta, dcutoff):
    f = OneEuroFilter(dt, mincutoff, beta, dcutoff)
    return np.array([f.filter(x) for x in data])


# ===============================
# Fenêtre X
# ===============================
fig_x, ax_x = plt.subplots()
plt.subplots_adjust(bottom=0.3)

line_raw_x, = ax_x.plot(mag_x, label="Mag_x (brut)")
line_filt_x, = ax_x.plot(apply_filter(mag_x, 0.01, 0.4, 1.0),
                         label="Filtré", color="red")

ax_x.set_title("Signal X")
ax_x.legend()

# Text boxes X
axbox_min_x = plt.axes([0.2, 0.2, 0.2, 0.05])
axbox_beta_x = plt.axes([0.45, 0.2, 0.2, 0.05])
axbox_d_x = plt.axes([0.7, 0.2, 0.2, 0.05])

t_min_x = TextBox(axbox_min_x, 'minCutoff', initial="0.01")
t_beta_x = TextBox(axbox_beta_x, 'beta', initial="0.4")
t_d_x = TextBox(axbox_d_x, 'dCutoff', initial="1.0")


def update_x(text):
    try:
        minc = float(t_min_x.text)
        beta = float(t_beta_x.text)
        dcut = float(t_d_x.text)

        filtered = apply_filter(mag_x, minc, beta, dcut)
        line_filt_x.set_ydata(filtered)
        fig_x.canvas.draw_idle()

    except ValueError:
        pass  # ignore si erreur de saisie


t_min_x.on_submit(update_x)
t_beta_x.on_submit(update_x)
t_d_x.on_submit(update_x)


# ===============================
# Fenêtre Y
# ===============================
fig_y, ax_y = plt.subplots()
plt.subplots_adjust(bottom=0.3)

line_raw_y, = ax_y.plot(mag_y, label="Mag_y (brut)")
line_filt_y, = ax_y.plot(apply_filter(mag_y, 0.01, 0.4, 1.0),
                         label="Filtré", color="red")

ax_y.set_title("Signal Y")
ax_y.legend()

# Text boxes Y
axbox_min_y = plt.axes([0.2, 0.2, 0.2, 0.05])
axbox_beta_y = plt.axes([0.45, 0.2, 0.2, 0.05])
axbox_d_y = plt.axes([0.7, 0.2, 0.2, 0.05])

t_min_y = TextBox(axbox_min_y, 'minCutoff', initial="0.01")
t_beta_y = TextBox(axbox_beta_y, 'beta', initial="0.4")
t_d_y = TextBox(axbox_d_y, 'dCutoff', initial="1.0")


def update_y(text):
    try:
        minc = float(t_min_y.text)
        beta = float(t_beta_y.text)
        dcut = float(t_d_y.text)

        filtered = apply_filter(mag_y, minc, beta, dcut)
        line_filt_y.set_ydata(filtered)
        fig_y.canvas.draw_idle()

    except ValueError:
        pass


t_min_y.on_submit(update_y)
t_beta_y.on_submit(update_y)
t_d_y.on_submit(update_y)


# ===============================
# Affichage
# ===============================
plt.show()
