import matplotlib.pyplot as plt


datafile = open("NAME OF DATA FILE !!!!", "r")

datalist = []
time = []

lines = datafile.readlines()

for i in range(0, len(lines)-1, 2):

    datalist.append(float(lines[i].strip()))
    time.append(float(lines[i+1].strip()))

datafile.close()

print(datalist)

plt.figure()

plt.plot(time, datalist)

plt.xlabel("Time (s)")
plt.ylabel("RPM")
plt.title("RPM vs Time")

plt.grid()
plt.show()


