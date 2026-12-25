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