import matplotlib.pyplot as plt
import numpy as np
import pandas as pd


quaternion_times = pd.read_csv('quaternion_products_times.csv')
# Clea column names
quaternion_times.columns = list(map(lambda s: s.strip(), quaternion_times.columns))

# Compute new columns
quaternion_times["time_to_receive"] = quaternion_times["Request received"] - quaternion_times["Request sent"]
quaternion_times["time_to_compute"] = quaternion_times["Response sent"] - quaternion_times["Request received"]
quaternion_times["time_send_back"] = quaternion_times["Response received"] - quaternion_times["Response sent"]

ax = quaternion_times.plot.bar(y=["time_to_receive", "time_to_compute", "time_send_back"], stacked=True, title="quaternion")

ax.set_xlabel("i")
ax.set_ylabel("time elapsed in ns")

plt.show()
