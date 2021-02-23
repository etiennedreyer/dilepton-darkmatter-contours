#Uncomment as needed!

########################
#fetch cross sections
#(needed prior to plots)
########################

plotType='massmass'
medType='axial'

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"

plotType='massmass'
medType='vector'

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"

plotType='couplingmass'
medType='axial'

#root -l -b "scripts/getDMCrossSectionGraphs.C(\"${medType}\", \"${plotType}\")"


###############
#massmass plots
###############

medType='axial'
plotType='massmass'
limitType='obs'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

limitType='exp'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

medType='vector'
limitType='obs'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

limitType='exp'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

#Vertically extend points at 1.6 TeV --> 2.0 TeV by hand
#root -l -b "scripts/extendY.C"


###################
#couplingmass plots
###################

medType='axial'
plotType='couplingmass'
limitType='obs'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

limitType='exp'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"


######################
#effcouplingmass plots
######################

medType='axial'
plotType='effcouplingmass'
limitType='obs'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"

limitType='exp'

#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"95\")"
#root -l -b "scripts/getDMExclusionCurve.C(\"${medType}\", \"${plotType}\", \"${limitType}\", \"90\")"
