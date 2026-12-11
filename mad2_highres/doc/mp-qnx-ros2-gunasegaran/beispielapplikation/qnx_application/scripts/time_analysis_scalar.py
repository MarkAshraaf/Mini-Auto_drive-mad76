import matplotlib.pyplot as plt
import numpy as np
import pandas as pd


scalar_times = pd.read_csv('scalar_products_times.csv')
# Clear column names
scalar_times.columns = list(map(lambda s: s.strip(), scalar_times.columns))

# Compute new columns
scalar_times["time_to_receive"] = scalar_times["Request received"] - scalar_times["Request sent"] 	#B-A
scalar_times["time_to_compute"] = scalar_times["Response sent"] - scalar_times["Request received"]	#C-B
scalar_times["time_send_back"] = scalar_times["Response received"] - scalar_times["Response sent"]	#D-C

#ax = scalar_times.plot.bar(y=["time_to_receive", "time_to_compute", "time_send_back"], stacked=True, title="scalar")
ax = scalar_times.plot.bar(y=["time_to_receive", "time_to_compute", "time_send_back"], stacked=True, title="scalar")


#ax.set_xlabel("i")
#ax.set_ylabel("time elapsed in ns")

plt.show()
