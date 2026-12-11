#!/usr/bin/env python3

import argparse

import matplotlib.pyplot as plt
import numpy as np
from scipy.interpolate import interp1d
from carparameters import CarParameters

p = CarParameters()

def parse_args():
	parser = argparse.ArgumentParser(
		description='Read whitespace-separated CSV files, filter vmax > 0, and identify steering angle.')
	parser.add_argument(
		'csv_files',
		nargs='+',
		default='02_00.csv',
		help='Path to the input CSV file (default: 02_00.csv)')
	return parser.parse_args()

def load_data(csv_file):
	data = np.genfromtxt(csv_file, names=True, delimiter=None, encoding=None)
	required_columns = {'kappa', 'vmax', 'deltan', 'delta'}
	missing_columns = required_columns.difference(data.dtype.names or ())
	if missing_columns:
		missing_list = ', '.join(sorted(missing_columns))
		raise ValueError(f'missing required columns: {missing_list}')
	return data

def id_linear_regression(deltan, delta, mask, plot=False):
	# Filter out rows where delta is close to zero
	x = deltan[mask]
	y = delta[mask]

	if x.size < 2:
		raise ValueError('need at least 2 samples for linear regression')

	# Perform linear regression
	slope, intercept = np.polyfit(x, y, 1)

	# plot data
	if plot:
		x_line = np.linspace(np.min(x), np.max(x), 100)
		y_line = slope * x_line + intercept
		plt.plot(x_line, 180*y_line/np.pi, linestyle='-', linewidth=1,
				 label=f'fit: delta = {slope:.4g} * deltan + {intercept:.4g}')
		
	return slope, intercept

def analyze_data(data):
	mask = data['vmax'] > 0.0
	deltan = data['deltan'][mask]
	delta = data['delta'][mask]
	
	id_linear_regression(deltan, delta, np.logical_and(deltan >= p.deltan_min,
													deltan < p.deltan_max), plot=True)

	# interpole delta at deltanmin and deltanmax
	deltamax = np.interp(p.deltan_max, deltan, delta)
	deltamin = np.interp(p.deltan_min, deltan, delta)
	print(f"deltamin={deltamin*180/np.pi:.4g}° at deltanmin={p.deltan_min:.4g}, deltamax={deltamax*180/np.pi:.4g}° at deltanmax={p.deltan_max:.4g}")

	plt.plot(deltan, delta*180/np.pi, marker='.', linestyle='None', label='samples')
	plt.xlabel('deltan')
	plt.ylabel('delta')
	plt.title('delta over deltan for vmax > 0')
	plt.grid(True)
	plt.legend()

def inverse_characteristic(data):
	mask = np.logical_and(data['vmax'] > 0.0, np.logical_and(data['deltan'] >= p.deltan_min, data['deltan'] <= p.deltan_max))
	delta2deltan = interp1d(data['delta'][mask], data['deltan'][mask], fill_value='extrapolate')

	# interpolate from delta to deltan (inverse steering characteristic) and plot
	deltan = np.linspace(p.deltan_min, p.deltan_max, 100)
	delta = p.delta_max * deltan / p.deltan_max
	deltan_interp = delta2deltan(delta)

	plt.figure()	
	plt.plot(delta*180/np.pi, deltan_interp, '-', label='inverse characteristic')
	plt.axhline(p.deltan_max, color='k', linestyle='--', linewidth=1)
	plt.axhline(p.deltan_min, color='k', linestyle='--', linewidth=1)
	plt.grid(True)
	plt.xlabel('required delta [°]')
	plt.ylabel('corrected deltan')


def main():
	args = parse_args()
	plt.figure()
	for file in args.csv_files:
		print(f"Processing file: {file}")
		data = load_data(file)
		analyze_data(data)
	inverse_characteristic(data)
	plt.show()

	

if __name__ == '__main__':
	main()
