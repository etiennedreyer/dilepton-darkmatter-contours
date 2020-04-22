mkdir -p output

###############
#massmass plots
###############

medType='axial'
plotType='massmass'
limitType='obs'

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

medType='vector'

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"
root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

###################
#couplingmass plots
###################

medType='axial'
plotType='couplingmass'
limitType='obs'

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

limitType='exp'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"
