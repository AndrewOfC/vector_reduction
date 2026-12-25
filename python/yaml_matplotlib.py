# MIT License
# 
# Copyright (c) 2026 Andrew Ellis Page
# 
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
# 
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
# 
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
# 
# SPDX short identifier: MIT
import bz2
import sys, os
import argparse
import yaml
import matplotlib.pyplot as plt
import json

def check_sources(job):
    success = True
    for plot in job["plots"]:
        if not os.path.exists(plot["data"]):
            print(f"Error: {plot['data']} does not exist")
            success = False
    return success

def gather_xs(job):
    file = job['plots'][0]['data']
    if file.endswith(".bz2"):
        records = json.load(bz2.open(file))['records']
    else:
        records = json.load(open(file))['records']
    
    key = job['xdata']
    return [ r[key] for r in records  ]

def gather_samples(job):

    ys = []
    for plot in job["plots"]:
        file = plot["data"]
        if file.endswith(".bz2"):
            records = json.load(bz2.open(file))['records']
        else:
            records = json.load(open(file))['records']

        label = plot['title']
        for field in job['fields']:
            key = field['key']
            ydata = [ r[key] for r in records ]
        ys.append((ydata, label))
    return ys


def mkSize(sx):
    sx = sx.split("x")
    sx = tuple(int(x) for x in sx)
    return (*sx, 'px')


def main():

    parser = argparse.ArgumentParser()

    parser.add_argument("file", help="Path to the YAML file")
    parser.add_argument("--size", default="800x600", help="Size of the plot")

    args = parser.parse_args()

    sz = mkSize(args.size)

    with open(args.file, "r") as f:
        job = yaml.safe_load(f)

    if not check_sources(job):
        sys.exit(2)

    yx, ax = plt.subplots(figsize=sz)
    xs = gather_xs(job)
    for plot in gather_samples(job):
        plt.plot(xs, plot[0], label=plot[1])

    ax.set(xlabel=job['xlabel'], ylabel=job['ylabel'], title=job['title'])

    plt.legend()

    if job.get('display'):
        plt.show()
    if 'output' in job:
        plt.savefig(job['output'])

    return

if __name__ == "__main__":
    main()