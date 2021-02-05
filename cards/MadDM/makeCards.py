import sys
import numpy as np

MY1scan = "[y*50 for y in range(4,100)]"
#MY1s = np.arange[200,6000,50]
#gAls = np.logspace(0.001,0.4,100)
oneToTen = np.array(range(1,10))
lastOnes = np.array([0.1,0.2,0.3,0.4])
gAls = np.concatenate((oneToTen*1e-4 , oneToTen*1e-3 , oneToTen*1e-2, lastOnes))

#print(gAls)

gAq = 0.1

i=0

for gAl in gAls:
    name = "run_couplingmass_A2_%s.dat" % str(i)
    f=open(name,"w+")

    f.write("import model /scratch/edreyer/MG_output/relic_couplingmass_A2_%s/DMsimp_s_spin1_%s\n" % (str(i),str(i)))
    f.write("define darkmatter xd\n")
    f.write("generate relic_density\n")
    f.write("output /scratch/edreyer/MG_output/relic_couplingmass_A2_%s\n" % str(i))
    f.write("launch\n")
    f.write("\n")
    f.write("#Dark matter, mediator masses, couplings\n")
    f.write("set MXd 10000\n")
    f.write("set MY1 scan:[y*50 for y in range(4,100)]\n")
    f.write("set gVXd 0.0\n")
    f.write("set gAXd 1.0\n")
    f.write("\n")
    f.write("#Vector couplings to quarks:\n")
    f.write("set gVd11 0.0\n")
    f.write("set gVd22 0.0\n")
    f.write("set gVd33 0.0\n")
    f.write("set gVu11 0.0\n")
    f.write("set gVu22 0.0\n")
    f.write("set gVu33 0.0\n")
    f.write("\n")
    f.write("#Vector couplings to leptons:\n")
    f.write("set gVl11 0.0\n")
    f.write("set gVl22 0.0\n")
    f.write("set gVl33 0.0\n")
    f.write("\n")
    f.write("#Axial-vector couplings to quarks:\n")
    f.write("set gAd11 %s\n" % str(gAq))
    f.write("set gAd22 %s\n" % str(gAq))
    f.write("set gAd33 %s\n" % str(gAq))
    f.write("set gAu11 %s\n" % str(gAq))
    f.write("set gAu22 %s\n" % str(gAq))
    f.write("set gAu33 %s\n" % str(gAq))
    f.write("\n")
    f.write("#Axial-vector couplings to leptons:\n")
    f.write("set gAl11 scan:[%s]\n" % str(gAl))
    f.write("set gAl22 %s\n" % str(gAl))
    f.write("set gAl33 %s\n" % str(gAl))
    f.write("\n")
    f.write("#Couplings to neutrinos:\n")
    f.write("set gnu11 %s\n" % str(gAl))
    f.write("set gnu22 %s\n" % str(gAl))
    f.write("set gnu33 %s\n" % str(gAl))
    f.write("\n")
    f.write("#Width of mediator\n")
    f.write("set WY1 AUTO\n")

    print("created card %s with gAl=%s" % (name,str(gAl)))

    f.close()
    i += 1