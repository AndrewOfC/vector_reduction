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
    with open(job['plots'][0]['data']) as f:
        records = json.load(f)[job['records']]
    key = job['xdata']
    return [ r[key] for r in records  ]

def gather_samples(job):

    ys = []
    for plot in job["plots"]:
        with open(plot["data"]) as f:
            records = json.load(f)[job['records']]
        label = plot['title']
        for field in job['fields']:
            key = field['key']
            ydata = [ r[key] for r in records ]
        ys.append((ydata, label))
    return ys

def main():

    parser = argparse.ArgumentParser()

    parser.add_argument("file", help="Path to the YAML file")

    args = parser.parse_args()

    with open(args.file, "r") as f:
        job = yaml.safe_load(f)

    if not check_sources(job):
        sys.exit(2)

    yx, ax = plt.subplots()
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