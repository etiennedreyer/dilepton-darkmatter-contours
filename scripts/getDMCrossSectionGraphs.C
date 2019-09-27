void getDMCrossSectionGraphs(std::string medTypeString, std::string plotTypeString)
{
    TString medType  = medTypeString;  //"axial" or "vector"
    TString plotType = plotTypeString; //"massmass" or "couplingmass"
    bool isCouplingScan = (plotType=="couplingmass");

    TString outfilename = "DMCrossSectionGraphs_"+medType+"_"+plotType;
    if(isCouplingScan) outfilename += "_mDM_10p0";
    TFile* outfile = new TFile("output/"+outfilename+".root","recreate");

    TNtupleD* outtuple = new TNtupleD("xsecTuple","xsecTuple","mass:width:massDM:xsec_truth:xsec_acc:acc");

    TMultiGraph* mgAcc     = new TMultiGraph();
    TMultiGraph* mgXsec    = new TMultiGraph();
    TMultiGraph* mgFidXsec = new TMultiGraph();
    TMultiGraph* mgWidth   = new TMultiGraph();

    mgAcc->SetName("mgAcc");
    mgXsec->SetName("mgXsec");
    mgFidXsec->SetName("mgFidXsec");
    mgWidth->SetName("mgWidth");

    TString infilename = "merged_DM_"+medType+"_ee_gDM_1p0";
    if(isCouplingScan) infilename += "_mDM_10p0";
    TFile* file = new TFile("data/"+infilename+".root","read");
    if(!file) cout << "It's not there!" << endl;
    TNtupleD* tuple = (TNtupleD*)file->Get("events")->Clone();

    vector<double> massesDM = {0.05};
    while(massesDM[massesDM.size()-1] < 1.58) massesDM.push_back(massesDM[massesDM.size()-1] + 0.025);

    vector<double> acc;
    vector<double> xsec;
    vector<double> fidXsec;
    vector<double> width;
    vector<double> fill;

    TString statusCond   = "status_l1==23 && status_l2==23";
    TString twoLepCond   = "(n_l1>0 && n_l2>0)";
    TString fiducialCond = "(pt_l1>30 && pt_l2>30 && TMath::Abs(eta_l1)<2.5 && TMath::Abs(eta_l2)<2.5 && m_ll>((1000*mass)-(2*width)))";

    TString yVar = isCouplingScan ? "gl" : "massDM";

    TString binning = isCouplingScan ? "(4850,0.150.,5.,1000,0.0001,0.1001)" : "(4850,0.150.,5.,340,0,1.7)";//"(350,2.,5.5,340,0,1.7)";

    cout << "Drawing the ntuple..." << endl;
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

    cout << "\n\n\nmass\twidth\tmassDM\txsec_truth\txsec_acc\tacc" << endl;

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

            double mass       = hTruth->GetXaxis()->GetBinCenter(xIndex);
            massDM            = hTruth->GetYaxis()->GetBinCenter(yIndex);
            double accBin     = (1.*nAcc)/nTruth;
            double widthBin   = hWidth->GetBinContent(xIndex,yIndex);
            double xsecBin    = hXsec->GetBinContent(xIndex,yIndex);
            double fidXsecBin = xsecBin*accBin;

            masses.push_back(mass);
            acc.push_back(accBin);
            xsec.push_back(xsecBin);
            fidXsec.push_back(fidXsecBin);
            width.push_back(widthBin);

            fill = {mass,hWidth->GetBinContent(xIndex,yIndex),massDM,xsecBin,xsecBin*accBin,accBin};
            outtuple->Fill(&fill[0]);

            cout << TString::Format("%.4f",mass)<<"\t"<<TString::Format("%.4f",widthBin)<<"\t"<<TString::Format("%.4f",massDM)<<"\t"<<TString::Format("%.4f",xsecBin)<<"\t"<<TString::Format("%.4f",fidXsecBin)<<"\t"<<TString::Format("%.4f",accBin) << endl;

        }

        if(massDM<0) continue;

        outfile->cd();

        TGraph* graphAcc = new TGraph(masses.size(),&masses[0],&acc[0]);
        TGraph* graphXsec = new TGraph(masses.size(),&masses[0],&xsec[0]);
        TGraph* graphFidXsec = new TGraph(masses.size(),&masses[0],&fidXsec[0]);
        TGraph* graphWidth = new TGraph(masses.size(),&masses[0],&width[0]);

        TString massDMString = (TString::Format("%.4f",massDM)).ReplaceAll(".","p");
        graphAcc->SetName("graphAcc_"+massDMString);
        graphXsec->SetName("graphXsec_"+massDMString);
        graphFidXsec->SetName("graphFidXsec_"+massDMString);
        graphWidth->SetName("graphWidth_"+massDMString);

        TString graphTitle = "";
        if(massDMString=="0p00" || massDMString=="1p60") graphTitle = "m_{#chi} = "+TString::Format("%.4f",massDM)+" TeV";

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

    exit(0);
}
