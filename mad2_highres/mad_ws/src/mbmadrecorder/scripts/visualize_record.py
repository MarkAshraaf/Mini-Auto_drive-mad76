#!/usr/bin/env python3

import json
import pathlib
from typing import Union, Dict
import datetime

import click
import pandas as pd
from flatdict import FlatDict
from collections import namedtuple
import matplotlib.pyplot as plt


def messages_from_jsonl(record_path: pathlib.Path) -> Dict[str, pd.DataFrame]:

    lines = [l for l in record_path.read_text().split("\n") if len(l) > 0]

    lines_as_dict = [json.loads(l) for l in lines]

    messages_df = pd.json_normalize(lines_as_dict, max_level=0)
    print(messages_df.head())

    # convert t to datetime
    messages_df["t"] = pd.to_datetime(messages_df["t"], format="%Y-%m-%dT%H:%M:%S.%f")

    message_names = list(messages_df["message"].unique())

    messages = {}

    for msg in message_names:

        msg_df = messages_df[messages_df["message"] == msg]

        msg_data = pd.DataFrame(msg_df["data"].to_list())
        msg_data = msg_data.set_index(msg_df["t"])

        print(msg_data.head())

        messages[msg] = msg_data
    
    return messages


def filter_timerange_from_df(df: pd.DataFrame, start: datetime.datetime, end: datetime.datetime):
    return df.loc[start:end]


@click.command()
@click.argument('track_path', type=click.Path(exists=True))
@click.argument('record_path', type=click.Path(exists=True))
@click.argument('start', type=click.DateTime())
@click.argument('stop', type=click.DateTime())
@click.argument('output_image_path', type=click.Path(exists=False))
def visualize_record(track_path: str,
                     record_path: str,
                     start: datetime.datetime,
                     stop: datetime.datetime,
                     output_image_path: str):

    track_path = pathlib.Path(track_path)
    record_path = pathlib.Path(record_path)

    output_image_path = pathlib.Path(output_image_path)
    output_image_path.mkdir(exist_ok=True)

    track_dict = json.loads(track_path.read_text())

    messages = messages_from_jsonl(record_path)
    message_names = list(messages.keys())
    print("Found %d messages: %s" % (len(message_names), message_names))

    caroutputsext_df = messages["caroutputsext"]
    planned_maneuver_df = messages["maneuver"]

    duration_viz = float((stop-start).seconds)

    print("Filtering dataframes between {:s} to {:s}".format(start.isoformat(), stop.isoformat()))
    caroutputsext_df = filter_timerange_from_df(caroutputsext_df, start, stop)
    planned_maneuver_df = filter_timerange_from_df(planned_maneuver_df, start, stop)

    caroutputsext_df["t_norm"] = (caroutputsext_df.index-start).total_seconds()
    planned_maneuver_df["t_norm"] = (planned_maneuver_df.index-start).total_seconds()

    PlotArea = namedtuple("PlotArea", field_names=["xlim", "ylim"])

    areas = [PlotArea(xlim=(0.3, 2.7), ylim=(0, 1.8)),
             PlotArea(xlim=(0, 3), ylim=(0, 0.5)),
             PlotArea(xlim=(0.3, 2.5), ylim=(0.05, 0.45)),
             PlotArea(xlim=(0.3, 2.7), ylim=(1.3, 2))]

    for i, area in enumerate(areas):

        xlim = area.xlim
        ylim = area.ylim
        a = 5
        delta_x = xlim[1]-xlim[0]
        delta_y = ylim[1]-ylim[0]
        fig, ax = plt.subplots(figsize=(a*delta_x, a*delta_y))

        # plot track edges & center line
        plot_track_area(track_dict, ax, caroutputsext_df, planned_maneuver_df, xlim=xlim, ylim=ylim)
        
        fig.suptitle("ROS2 trajectory planning in track area x=%s, y=%s" % (str(xlim), str(ylim)))
        # fig.suptitle("Trajectory planning at {:%Y-%m-%d %H:%M:%S} for {:d} seconds\nRecord file: `{:s}`".format(start, int(duration_viz), record_path.name))
        # plt.tight_layout()
        # plt.show()
        # fig.subplots_adjust(bottom=0.3)

        plot_basename = "%02d_%.1f_%.1f_%.1f_%.1f.png" % (i, xlim[0], xlim[1], ylim[0], ylim[1])
        fig.savefig(output_image_path / plot_basename, dpi=300)

    # fig.savefig(output_image_path, dpi=300)

def plot_track_area(track_dict, ax, caroutputsext_df, planned_maneuver_df, xlim=[0, 3], ylim=[0, 2]):
    # plot track edges & center line
    left_spline_dict = track_dict["leftSpline"]
    right_spline_dict = track_dict["rightSpline"]
    center_spline_dict = track_dict["centerSpline"]
    ax.plot(center_spline_dict["s1"], center_spline_dict["s2"], color="#46f073", ls="--", label="reference path")
    ax.plot(left_spline_dict["s1"], left_spline_dict["s2"], color="k", lw=5)
    ax.plot(right_spline_dict["s1"], right_spline_dict["s2"], color="k", lw=5)

    # plot driven path
    ax.plot(caroutputsext_df["s1"], caroutputsext_df["s2"], color="r", lw=3, label="driven path")

    caroutputsext_df_1hz = caroutputsext_df.resample("1s").first()
    ax.scatter(caroutputsext_df_1hz["s1"], caroutputsext_df_1hz["s2"], color="r", marker="^", label="time")
    for _, pose in caroutputsext_df_1hz.iterrows():
        ax.text(pose["s1"]-0.05, pose["s2"]-0.05, "%.2fs" % pose["t_norm"], color="r")

    # plot trajectories
    alpha = 0.9
    for _, pm in planned_maneuver_df.iterrows():
        traj_line = ax.plot(pm["s1"], pm["s2"], alpha=alpha)[-1]
        traj_color = traj_line.get_color()
        ax.scatter(pm["s1"][0], pm["s2"][0], color=traj_color, alpha=alpha)
        ax.text(pm["s1"][0], pm["s2"][0]+0.02, "$t_p=%.2f$s" % pm["t_norm"],
                color=traj_color, size=10, usetex=True)

    ax.set_xlim(xlim)
    ax.set_ylim(ylim);
    ax.grid()
    ax.set_xlabel("$x_1$ [m]")
    ax.set_ylabel("$x_2$ [m]")
    ax.legend()


if __name__ == "__main__":
    visualize_record()
