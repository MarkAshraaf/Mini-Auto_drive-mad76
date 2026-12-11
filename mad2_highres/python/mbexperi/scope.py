#!/usr/bin/env python3


#
# @brief Online scope
#    
# Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
#  
# This file is part of MAD.
# MAD is free software: you can redistribute it and/or modify it under the terms
 
# of the GNU General Public License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
# MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
# without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICUL AR PURPOSE.
# See the GNU General Public License for more details.
# You should have received a copy of the GNU General Public License along with MAD.
# If not, see <https://www.gnu.org/licenses/>.
#

from time import perf_counter

import matplotlib.pyplot as plt

class Scope:
    def __init__(self, plot_interval=1.0 / 10.0, max_plot_points=1000, time_window=10.0):
        self.signals = []
        self.data = []
        self.time = []
        self._signal_indices = {}
        self.figure = None
        self.axes = []
        self.lines = []
        self.plot_interval = plot_interval
        self.max_plot_points = max_plot_points
        self.time_window = time_window
        self._last_plot_update = None
        self._latest_time = None
        self._pending_signal_indices = set()

    def register_signal(self, name):
        if name in self._signal_indices:
            raise ValueError(f"Signal already registered: {name}")
        self._signal_indices[name] = len(self.signals)
        self.signals.append(name)
        self.data.append([])
        self.time.append([])

    def add_data(self, signal, value, t):
        try:
            signal_index = self._signal_indices[signal]
        except KeyError as error:
            raise ValueError(f"Unknown signal: {signal}") from error
        self.data[signal_index].append(value)
        self.time[signal_index].append(t)
        self._latest_time = t if self._latest_time is None else max(self._latest_time, t)
        self._pending_signal_indices.add(signal_index)
        self._update_plot()

    def get_data(self):
        return self.time, self.data

    def _update_plot(self):
        if self.figure is None:
            plt.ion()
            self.figure, axes = plt.subplots(len(self.signals), 1, sharex=True)
            self.axes = [axes] if len(self.signals) == 1 else list(axes)
            self.lines = [
                axis.plot([], [], label=name)[0]
                for axis, name in zip(self.axes, self.signals)
            ]
            for axis, name in zip(self.axes, self.signals):
                axis.set_ylabel(name)
                axis.grid(True)
            self.axes[-1].set_xlabel("Time [s]")
            self.figure.tight_layout()
            self.figure.show()

        now = perf_counter()
        if (
            self._last_plot_update is not None
            and now - self._last_plot_update < self.plot_interval
        ):
            return

        for signal_index in self._pending_signal_indices:
            axis = self.axes[signal_index]
            line = self.lines[signal_index]
            times = self.time[signal_index]
            values = self.data[signal_index]
            line.set_data(times[-self.max_plot_points:], values[-self.max_plot_points:])
            axis.relim()
            axis.autoscale_view(scalex=False)
        if self._latest_time is not None:
            self.axes[-1].set_xlim(
                self._latest_time - self.time_window,
                self._latest_time,
            )
        self.figure.canvas.draw_idle()
        self.figure.canvas.flush_events()
        self._last_plot_update = now
        self._pending_signal_indices.clear()