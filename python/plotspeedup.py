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

import argparse
import re

import matplotlib.pyplot as plt
import numpy as np
import json
import bz2

def gatherSamples(data, sample_count_limit, keys, sample_start=100, sample_step=100):
    x = []
    ys = []
    next_sample = sample_start
    for d in data['records']:
        count = d['sample_count']
        if count < next_sample:
            continue
        entry = [d[key] for key in keys]
        x.append(count)
        ys.append(entry)
        if x[-1] > sample_count_limit:
            break
        next_sample += sample_step
    return x,ys

def plot_comparison(args):

    labels = ("before vector accumulate", "after vector accumulate")

    speedup, ax = plt.subplots()

    ax.set(xlabel="Sample Count",
           ylabel="Speedup",
           title=f"Speedup vs Simple Implementation")

    for i, f in enumerate(args.file):
        data = json.load(open(f))
        machine = data.get("machine", "Unknown Machine")

        keys = ("std_simd_speedup",)
        x,ys = gatherSamples(data, args.sample_count_limit, keys)

        y = [ys[j][0] for j in range(len(x))]
        plt.plot(x, y, label=labels[i])

    plt.legend()
    plt.show()


    return

Labels = {
        "std_reduce_speedup": "std::reduce",
        "std_simple_simd_speedup": "Simple SIMD",
        "std_simd_speedup": "Unfolded SIMD",
        "cpu_speedup": "Unfolded CPU",
        "intrinsic_speedup": "Intrinsics",
        "std_vararg_speedup": "Varargs",
        "std_vararg_speedup_simd": "Varargs SIMD",
        "std_execution_par_speedup": "Execution Parallel",
        "threaded_speedup": "Threaded",
        "sve_speedup": "SVE",
        "simd_std_speedup": "std::reduce with simd",
        "threaded_speedup": "threaded reduction",
        "thread_stride_speedup": "threaded reduction w/stride"
    }

def LabelCheck(record):
    for key in Labels.keys():
        if key not in record:
            return False
    return True

def scrub_compiler_options(opts):
    removes = {"-Wall", "-Wextra", "-Wpedantic", "-Werror", "-mavx2", "-DPARALLEL"}

    opts = opts.split()
    opts = [opt for opt in opts if opt not in removes]
    opts = " ".join(opts)
    r = re.compile(r"\s+")
    opts = r.sub(" ", opts)

    return opts

def mkSize(sx):
    sx = sx.split("x")
    sx = tuple(int(x) for x in sx)
    return (*sx, 'px')

def main():

    parser = argparse.ArgumentParser()
    parser.add_argument("file", nargs="+", help="profile json file")
    parser.add_argument("-r", "--render", action="store_true", help="Render the plot")
    parser.add_argument("--sample-count-limit", type=int, default=7000, help="Sample count limit")
    parser.add_argument("--plot-compare", action="store_true", help="Plot comparison")
    parser.add_argument("--skip-sve", action="store_true", help="Skip SVE")
    parser.add_argument("--size", default="800x600", help="Size of the plot")
    parser.add_argument("-m", "--machine", help="Override Machine name")
    args = parser.parse_args()

    if args.plot_compare:
        plot_comparison(args)
        return

    sz = mkSize(args.size)

    for file in args.file:

        if file.endswith(".bz2"):
            data = json.load(bz2.open(file))
        else:
            data = json.load(open(file))

        machine = args.machine or data.get("cpu_name") or data.get("machine", "unknown")
        keys = ("std_reduce_speedup", "std_simple_simd_speedup", "std_simd_speedup", "cpu_speedup", "intrinsic_speedup", "std_vararg_speedup_simd")

        x,ys = gatherSamples(data, args.sample_count_limit, keys)

        speedup_std_reduce, ax = plt.subplots(figsize=sz)

        for i, key in enumerate(keys):
            y = [ ys[j][i] for j in range(len(x)) ]
            plt.plot(x,y, label=Labels[key])

        title = f"Speedup vs Simple Implementation\n{machine}"
        if 'compiler_options' in data:
            opts = scrub_compiler_options(data['compiler_options'])
            title += f"\n{opts}"

        ax.set(xlabel="Sample Count",
               ylabel="Speedup",
               title=title)

        plt.legend()
        if args.render:
            output_name = file.replace(".json.bz2", ".png")
            output_name = output_name.replace(".json", ".png")
            plt.savefig(output_name)
            print(f"rendered {output_name}")
        else:
            plt.show()

    return

if __name__ == "__main__":
    main()
#data = np.loadtxt("speedup.csv", delimiter=",")
#
# plt.plot(data[:,0], data[:,1])
# plt.xlabel("Vector Length")
# plt.ylabel("Speedup vs Scalar")
# plt.xscale("log")
# plt.show()
