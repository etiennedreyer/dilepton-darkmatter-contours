void makeAccEffGraphs()
{
    TString medType = "axial";
    bool isCouplingScan = true;

    TString outfilename = "makeAccEffGraphs_"+medType;
    if(isCouplingScan) outfilename += "_mDM_10p0";
    TFile* outfile = new TFile(outfilename+".root","recreate");

    TNtupleD* outtuple = new TNtupleD("xsecTuple","xsecTuple","mass:width:massDM:xsec_truth:xsec_acc:acc");

    TMultiGraph* mgAcc     = new TMultiGraph();
    TMultiGraph* mgXsec    = new TMultiGraph();
    TMultiGraph* mgFidXsec = new TMultiGraph();
    TMultiGraph* mgWidth   = new TMultiGraph();

    mgAcc->SetName("mgAcc");
    mgXsec->SetName("mgXsec");
    mgFidXsec->SetName("mgFidXsec");
    mgWidth->SetName("mgWidth");

    TString infilename = "data/merged_DM_"+medType+"_ee_gDM_1p0";
    if(isCouplingScan) infilename += "_mDM_10p0";
    TFile* file = new TFile("/Users/Ets/Documents/Stelzer/Dilepton/DarkMatter/DM_axial_ee_gDM_1p0/"+infilename+".root","read");
    if(!file) cout << "It's not there!" << endl;
    TNtupleD* tuple = (TNtupleD*)file->Get("events")->Clone();

    vector<double> massesDM = {0.05};
    while(massesDM[massesDM.size()-1] < 1.58) massesDM.push_back(massesDM[massesDM.size()-1] + 0.025);

//    for(int j=0; j<massesDM.size(); j++)
//    {
        //vector<double> masses = {2.5,3.0,3.5,4.0,4.5,5.0,5.5}; //{3.0,3.5,4.0};
        //vector<double> masses = {2.5,3.0,3.1,3.2,3.3,3.4,3.5,3.6,3.7,3.8,3.9,4.0,4.1,4.2,4.3,4.4,4.5,5.0,5.5}; //{3.0,3.5,4.0};
	vector<double> acc;
	vector<double> xsec;
	vector<double> fidXsec;
        vector<double> width;
        vector<double> fill;

  //      for(int i=0; i<masses.size(); i++)
  //      {
            //TString massCond     = "(TMath::Abs(mass - "+TString::Format("%.2f",masses[i])+") < 0.01)";
            //TString massDMCond   = "(TMath::Abs(massDM - "+TString::Format("%.2f",massesDM[j])+") < 0.01)";
            TString statusCond   = "status_l1==23 && status_l2==23";
            TString twoLepCond   = "(n_l1>0 && n_l2>0)";
            TString fiducialCond = "(pt_l1>30 && pt_l2>30 && TMath::Abs(eta_l1)<2.5 && TMath::Abs(eta_l2)<2.5 && m_ll>((1000*mass)-(2*width)))";

            TString yVar = isCouplingScan ? "gl" : "massDM";

            TString binning = isCouplingScan ? "(4850,0.150.,5.,101,0.0005,0.1005)" : "(4850,0.150.,5.,340,0,1.7)";//"(350,2.,5.5,340,0,1.7)";

            tuple->Draw(yVar+":mass>>hWidth"+binning,"100*width/(mass*1000.)","goff");
            tuple->Draw(yVar+":mass>>hXsec"+binning,"xsec*1000.","goff");
            int nTruthTotal = tuple->Draw(yVar+":mass>>hTruth"+binning,"","goff");
            int nAccTotal   = tuple->Draw(yVar+":mass>>hAcc"+binning,fiducialCond,"goff");

            //int nTruth = tuple->Draw("xsec*1000:width/(mass*1000.)", massCond + "&&" + massDMCond, "goff");
            //int nAcc = tuple->Draw("xsec*1000:width/(mass*1000.)", massCond + "&&" + massDMCond + "&&" + statusCond + "&&" + twoLepCond + "&&" + fiducialCond, "goff");
            //int nAcc = tuple->Draw("xsec*1000:width/(mass*1000.)", massCond + "&&" + massDMCond + "&&" + fiducialCond, "goff");

            TH1D* hWidth = (TH1D*)gROOT->FindObject("hWidth");
            TH1D* hXsec = (TH1D*)gROOT->FindObject("hXsec");
            TH1D* hTruth = (TH1D*)gROOT->FindObject("hTruth");
            TH1D* hAcc = (TH1D*)gROOT->FindObject("hAcc");

            hWidth->Divide(hTruth);
            hXsec->Divide(hTruth);

	    for(int yIndex=1; yIndex<=hTruth->GetNbinsY(); yIndex++)
	    {

		vector<double> acc;
		vector<double> xsec;
		vector<double> fidXsec;
		vector<double> width;
		vector<double> fill;
                vector<double> masses;
                double massDM = -999.;

		for(int xIndex=1; xIndex<=hTruth->GetNbinsX(); xIndex++)
		{
                    int nTruth = hTruth->GetBinContent(xIndex,yIndex);
                    int nAcc   = hAcc->GetBinContent(xIndex,yIndex);
                    if(nTruth<1 || nAcc<1) continue;

                    double mass     = hTruth->GetXaxis()->GetBinCenter(xIndex);
                    massDM   = hTruth->GetYaxis()->GetBinCenter(yIndex);
                    double accBin   = (1.*nAcc)/nTruth;
                    double widthBin = hWidth->GetBinContent(xIndex,yIndex);
                    double xsecBin  = hXsec->GetBinContent(xIndex,yIndex);

                    masses.push_back(mass);
		    acc.push_back(accBin);
		    xsec.push_back(xsecBin);
		    fidXsec.push_back(xsecBin*accBin);
		    width.push_back(widthBin);

		    fill = {mass,hWidth->GetBinContent(xIndex,yIndex),massDM,xsecBin,xsecBin*accBin,accBin};
		    outtuple->Fill(&fill[0]);

		    //cout << "acceptance at mass " <<  masses[i] << " is " << acc[i] << endl;

                }

                if(massDM<0) continue;

		outfile->cd();

		TGraph* graphAcc = new TGraph(masses.size(),&masses[0],&acc[0]);
		TGraph* graphXsec = new TGraph(masses.size(),&masses[0],&xsec[0]);
		TGraph* graphFidXsec = new TGraph(masses.size(),&masses[0],&fidXsec[0]);
		TGraph* graphWidth = new TGraph(masses.size(),&masses[0],&width[0]);

                TString massDMString = (TString::Format("%.3f",massDM)).ReplaceAll(".","p");
		graphAcc->SetName("graphAcc_"+massDMString);
		graphXsec->SetName("graphXsec_"+massDMString);
		graphFidXsec->SetName("graphFidXsec_"+massDMString);
		graphWidth->SetName("graphWidth_"+massDMString);

                TString graphTitle = "";
                if(massDMString=="0p00" || massDMString=="1p60") graphTitle = "m_{#chi} = "+TString::Format("%.3f",massDM)+" TeV";

                graphAcc->SetTitle(graphTitle);
                graphXsec->SetTitle(graphTitle);
                graphFidXsec->SetTitle(graphTitle);
                graphWidth->SetTitle(graphTitle);

                mgAcc->Add(graphAcc);
		mgXsec->Add(graphXsec);
		mgFidXsec->Add(graphFidXsec);
		mgWidth->Add(graphWidth);

    }

    outfile->cd();

    mgAcc->Write();
    mgXsec->Write();
    mgFidXsec->Write();
    mgWidth->Write();
    outtuple->Write();

    outfile->Close();
}
