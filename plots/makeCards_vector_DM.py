import os

indir="/Users/Ets/Documents/Stelzer/Dilepton/DarkMatter/DM_axial_ee_gDM_1p0/"
outdir="/Users/Ets/Documents/Stelzer/Dilepton/DarkMatter/DM_axial_ee_gDM_1p0/plots/"
medType="vector"
channels=["ee"]
massesDM=["100"]
masses=["600","1200","1800"]
couplings=["0p01"]
#variables=["n_l1","pdgid_l1","e_l1","px_l1","py_l1","pz_l1","pt_l1","eta_l1","phi_l1","n_l2","pdgid_l2","e_l2","px_l2","py_l2","pz_l2","pt_l2","eta_l2","phi_l2","m_ll"]
variables=["pt_lead","pt_sublead","eta_lead","eta_sublead","phi_lead","phi_sublead","m_ll"]
conditions=["truth","acc"]
massString={
            "600": "0p6",
            "1200": "1p2",
            "1800": "1p8",
           }
varExpr={
        "pt_lead":    "pt_l1*(pt_l1>=pt_l2) + pt_l2*(pt_l2>pt_l1)",
        "pt_sublead": "pt_l1*(pt_l1<pt_l2) + pt_l2*(pt_l2<=pt_l1)",
        "eta_lead":    "eta_l1*(pt_l1>=pt_l2) + eta_l2*(pt_l2>pt_l1)",
        "eta_sublead": "eta_l1*(pt_l1<pt_l2) + eta_l2*(pt_l2<=pt_l1)",
        "phi_lead":    "phi_l1*(pt_l1>=pt_l2) + phi_l2*(pt_l2>pt_l1)",
        "phi_sublead": "phi_l1*(pt_l1<pt_l2) + phi_l2*(pt_l2<=pt_l1)",
        "m_ll": "m_ll",
        }
condExpr={
         "truth": "",
         "acc": "&& (pt_l1>30 && pt_l2>30 && TMath::Abs(eta_l1)<2.5 && TMath::Abs(eta_l2)<2.5 && m_ll>((1000*mass)-(2*width)))" ,
         }
titlex={
        "m_ll":  "m_{ll} [GeV]",
        "pt_lead": "lead p_{T} [GeV]",
        "pt_sublead": "sublead p_{T} [GeV]",
        "phi_lead": "lead #phi",
        "phi_sublead": "sublead #phi",
        "eta_lead": "lead #eta",
        "eta_sublead": "sublead #eta",
       }
minx={
     "pt_lead":  0,
     "pt_sublead":  0,
     "eta_lead": "-4",
     "eta_sublead": "-4",
     "phi_lead": "-3.5",
     "phi_sublead": "-3.5",
     "m_ll": 0,
    }
maxx={
     "pt_lead":  1500,
     "pt_sublead":  1500,
     "eta_lead": "4",
     "eta_sublead": "4",
     "phi_lead": "3.5",
     "phi_sublead": "3.5",
     "m_ll": 2500,
    }
channellabel={
              "mumu": "#mu#mu",
              "ee": "ee",
             }
linecolor={
           "600":  2,
           "1200": 8,
           "1800": 9,
          }

linestyle={
           "truth": 1,
           "acc"  : 1,
          }
binning={
        "pt_lead": "(300,0,1500)",
        "pt_sublead": "(300,0,1500)",
        "m_ll": "(500,0,2500)",
        "eta_lead": "(100,-4,4)",
        "eta_sublead": "(100,-4,4)",
        "phi_lead": "(100,-3.5,3.5)",
        "phi_sublead": "(100,-3.5,3.5)",
       }

for channel in channels:
    for massDM in massesDM:
        for mass in masses:
            for coupling in couplings:
                for var in variables:
                    for cond in conditions:
                        card="card_%s_%s_%s_%s_%s_%s.dat" % (medType, mass, massDM, coupling, var, cond)
                        f=open(outdir + card,"w+")
                        f.write("file: %smerged_DM_%s_ee_gDM_1p0.root\n" % (indir,medType))
                        #f.write("name: can_%s\n" % var)
                        f.write("name: events\n")
                        f.write("var: %s\n" % varExpr[var])
                        f.write("cond: (TMath::Abs(1000*mass - %s) < 10) && (TMath::Abs(1000*massDM - %s) < 10) %s\n" % (mass,massDM,condExpr[cond]))
                        f.write("binning: %s\n" % (binning[var] if var in binning else ""))
                        f.write("logy: 1\n")
                        f.write("title: m_{Z'} = %s GeV (%s) \n" % (mass,cond))
                        f.write("titley: Events\n")
                        f.write("titlex: %s\n" % (titlex[var] if var in titlex else var))
                        f.write("minx: %s\n" % (minx[var] if var in minx else "0"))
                        f.write("maxx: %s\n" % (maxx[var] if var in maxx else "4000"))
                        f.write("miny: 0.5\n")
                        f.write("maxy: 5e5\n")
                        f.write("linecolor: %s\n" % (linecolor[mass] if mass in linecolor else "2"))
                        f.write("linestyle: %s\n" % linestyle[cond])
                        f.write("atlas: Simulation\n")
                        f.write("atlasx: 0.6\n")
                        f.write("latex: %s Z'_{DM} \\rightarrow %s\n" % (medType, channellabel[channel]))
                        f.write("latexx: 0.68\n")
                        f.write("latexy: 0.77\n")
                        f.write("sublatex: 10k events\n")
                        f.write("sublatexx: 0.73\n")
                        f.write("sublatexy: 0.69\n")
                        f.write("subsublatex: m_{#chi} = %s GeV\n" % massDM)
                        f.write("subsublatexx: 0.2\n")
                        f.write("subsublatexy: 0.85\n")
                        f.write("legendminx: 0.2\n") #% (0.2))
                        f.write("legendmaxx: 0.5\n") #% (0.5))
                        f.write("legendminy: 0.65\n") #% (0.65))
                        f.write("legendmaxy: 0.83\n") #% (0.83))

                        print "writing " + card

                        f.close()
