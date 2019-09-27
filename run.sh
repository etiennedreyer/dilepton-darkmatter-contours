medType='axial'
#medType='vector'
#plotType='massmass'
plotType='couplingmass'
limitType='obs'
#limitType='exp'

root -l -b "getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"
root -l -b "getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\")"
