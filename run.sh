mkdir -p output

medType='axial'
#medType='vector'
plotType='massmass'
#plotType='couplingmass'
limitType='obs'
#limitType='exp'
CL=90

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"
root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"${CL}\")"
