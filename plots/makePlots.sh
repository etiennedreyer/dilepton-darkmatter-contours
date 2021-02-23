#point to executable of https://gitlab.cern.ch/edreyer/canvascleaner
#canvasclean="/afs/cern.ch/work/e/edreyer/public/canvascleaner/build/x86_64-centos7-gcc62-opt/bin/canvascleaner"
canvasclean="/home/edreyer/project/edreyer/canvascleaner/build/canvascleaner"
#canvasclean="/Users/Ets/Documents/Stelzer/Terminal/canvascleaner/build/canvascleaner"

### inv mass ###
#$canvasclean card_axial_4000_1000_0p1_m_ll_truth.dat card_axial_3400_1000_0p1_m_ll_truth.dat card_axial_2800_1000_0p1_m_ll_truth.dat
#$canvasclean card_axial_4000_1000_0p1_m_ll_acc.dat card_axial_3400_1000_0p1_m_ll_acc.dat card_axial_2800_1000_0p1_m_ll_acc.dat
#$canvasclean card_vector_600_100_0p01_m_ll_truth.dat card_vector_1200_100_0p01_m_ll_truth.dat card_vector_1800_100_0p01_m_ll_truth.dat
#$canvasclean card_vector_600_100_0p01_m_ll_acc.dat card_vector_1200_100_0p01_m_ll_acc.dat card_vector_1800_100_0p01_m_ll_acc.dat

### lead, sublead pt (acc) ###
#$canvasclean card_axial_4000_1000_0p1_pt_lead_acc.dat card_axial_3400_1000_0p1_pt_lead_acc.dat card_axial_2800_1000_0p1_pt_lead_acc.dat
#$canvasclean card_axial_4000_1000_0p1_pt_sublead_acc.dat card_axial_3400_1000_0p1_pt_sublead_acc.dat card_axial_2800_1000_0p1_pt_sublead_acc.dat
#$canvasclean card_vector_600_100_0p01_pt_lead_acc.dat card_vector_1200_100_0p01_pt_lead_acc.dat card_vector_1800_100_0p01_pt_lead_acc.dat
#$canvasclean card_vector_600_100_0p01_pt_sublead_acc.dat card_vector_1200_100_0p01_pt_sublead_acc.dat card_vector_1800_100_0p01_pt_sublead_acc.dat

### lead, sublead eta (acc) ###
#$canvasclean card_axial_4000_1000_0p1_eta_lead_acc.dat card_axial_3400_1000_0p1_eta_lead_acc.dat card_axial_2800_1000_0p1_eta_lead_acc.dat
#$canvasclean card_axial_4000_1000_0p1_eta_sublead_acc.dat card_axial_3400_1000_0p1_eta_sublead_acc.dat card_axial_2800_1000_0p1_eta_sublead_acc.dat
#$canvasclean card_vector_600_100_0p01_eta_lead_acc.dat card_vector_1200_100_0p01_eta_lead_acc.dat card_vector_1800_100_0p01_eta_lead_acc.dat
#$canvasclean card_vector_600_100_0p01_eta_sublead_acc.dat card_vector_1200_100_0p01_eta_sublead_acc.dat card_vector_1800_100_0p01_eta_sublead_acc.dat

### lead, sublead pt (truth) ###
#$canvasclean card_axial_4000_1000_0p1_pt_lead_truth.dat card_axial_3400_1000_0p1_pt_lead_truth.dat card_axial_2800_1000_0p1_pt_lead_truth.dat
#$canvasclean card_axial_4000_1000_0p1_pt_sublead_truth.dat card_axial_3400_1000_0p1_pt_sublead_truth.dat card_axial_2800_1000_0p1_pt_sublead_truth.dat
#$canvasclean card_vector_600_100_0p01_pt_lead_truth.dat card_vector_1200_100_0p01_pt_lead_truth.dat card_vector_1800_100_0p01_pt_lead_truth.dat
#$canvasclean card_vector_600_100_0p01_pt_sublead_truth.dat card_vector_1200_100_0p01_pt_sublead_truth.dat card_vector_1800_100_0p01_pt_sublead_truth.dat

### lead, sublead eta (truth) ###
#$canvasclean card_axial_4000_1000_0p1_eta_lead_truth.dat card_axial_3400_1000_0p1_eta_lead_truth.dat card_axial_2800_1000_0p1_eta_lead_truth.dat
#$canvasclean card_axial_4000_1000_0p1_eta_sublead_truth.dat card_axial_3400_1000_0p1_eta_sublead_truth.dat card_axial_2800_1000_0p1_eta_sublead_truth.dat
#$canvasclean card_vector_600_100_0p01_eta_lead_truth.dat card_vector_1200_100_0p01_eta_lead_truth.dat card_vector_1800_100_0p01_eta_lead_truth.dat
#$canvasclean card_vector_600_100_0p01_eta_sublead_truth.dat card_vector_1200_100_0p01_eta_sublead_truth.dat card_vector_1800_100_0p01_eta_sublead_truth.dat

### mass grids ###
#$canvasclean card_massGrid_vector_massmass.dat
#$canvasclean card_massGrid_axial_massmass.dat
#$canvasclean card_massGrid_axial_couplingmass.dat

### width, acceptance, xsec ###
#$canvasclean card_width_axial.dat
#$canvasclean card_acc_axial.dat
#$canvasclean card_xsec_truth_axial.dat
#$canvasclean card_xsec_acc_axial.dat

#$canvasclean card_width_vector.dat
#$canvasclean card_acc_vector.dat
#$canvasclean card_xsec_truth_vector.dat
#$canvasclean card_xsec_acc_vector.dat

### contours ###
#$canvasclean card_contour_axial_massmass_obs_CL95.dat card_contour_axial_massmass_obs_CL95_low.dat
#$canvasclean card_contour_vector_massmass_obs_CL95.dat card_contour_vector_massmass_obs_CL95_low.dat
$canvasclean card_contour_axial_couplingmass_obs_CL95.dat card_contour_axial_couplingmass_exp_CL95.dat

#$canvasclean card_contour_axial_massmass_obs_CL90.dat card_contour_axial_massmass_obs_CL90_low.dat
#$canvasclean card_contour_vector_massmass_obs_CL90.dat card_contour_vector_massmass_obs_CL90_low.dat
#$canvasclean card_contour_axial_couplingmass_obs_CL90.dat card_contour_axial_couplingmass_exp_CL90.dat

### compare 90% and 95% contours (will overwrite CL90 contours above) ###
#$canvasclean card_contour_axial_massmass_obs_CL90.dat card_contour_axial_massmass_obs_CL95.dat card_contour_axial_massmass_obs_CL95_low.dat
#$canvasclean card_contour_vector_massmass_obs_CL90.dat card_contour_vector_massmass_obs_CL95.dat card_contour_vector_massmass_obs_CL95_low.dat
#$canvasclean card_contour_axial_couplingmass_obs_CL90.dat card_contour_axial_couplingmass_exp_CL90.dat card_contour_axial_couplingmass_obs_CL95.dat card_contour_axial_couplingmass_exp_CL95.dat

### cross section vs DM mass ###
#$canvasclean card_xsecVsMassDM_truth_axial_2p6TeV.dat card_xsecVsMassDM_truth_axial_2p8TeV.dat card_xsecVsMassDM_truth_axial_3TeV.dat card_xsecVsMassDM_truth_axial_3p2TeV.dat

### contour width check ###
#$canvasclean card_contour_axial_doWidthOffset.dat card_contour_axial.dat card_contour_axial_low.dat
#$canvasclean card_contour_vector_doWidthOffset.dat card_contour_vector.dat card_contour_vector_low.dat
