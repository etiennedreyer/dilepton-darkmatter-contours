void getDMCrossSectionGraphs(std::string medTypeString, std::string plotTypeString)
{
    TString medType  = medTypeString;  //"axial" or "vector"
    TString plotType = plotTypeString; //"massmass" or "couplingmass"
    bool isCouplingScan = (plotType=="couplingmass");
    bool isFlippedScan  = false && isCouplingScan;

    TString infilename = "merged_DM_"+medType+"_ee_gDM_1p0";
    if(isCouplingScan) infilename += "_mDM_10p0";
    TFile* file = new TFile("data/"+infilename+".root","read");
    if(!file) cout << "It's not there!" << endl;
    TNtupleD* tuple = (TNtupleD*)file->Get("events")->Clone();

    TString statusCond   = "status_l1==23 && status_l2==23";
    TString twoLepCond   = "(n_l1>0 && n_l2>0)";
    TString fiducialCond = "(pt_l1>30 && pt_l2>30 && TMath::Abs(eta_l1)<2.5 && TMath::Abs(eta_l2)<2.5 && m_ll>((1000*mass)-(2*width)))";

    TString xVar = isFlippedScan ? "gl"   : "mass";
    TString yVar = isFlippedScan ? "mass" : isCouplingScan ? "gl" : "massDM";

    TString xTitle = isFlippedScan ? "g_{l}" : "m_{Z'} [TeV]";

    TString binning = isFlippedScan ? "(4000,0.00005,0.40005,5800,0.2005,6.0005)" : isCouplingScan ? "(5800,0.2005,6.0005,4000,0.00005,0.40005)" : "(5800,0.2005,6.0005,33,-0.025,1.625)";//"(350,2.,5.5,340,0,1.7)";

    //Make maps of y versus x with weight z
    cout << "Drawing the ntuple..." << endl;
                      tuple->Draw(yVar + ":" + xVar + ">>hWidth" + binning, "100*width/(mass*1000.)", "goff");  //width
                      tuple->Draw(yVar + ":" + xVar + ">>hXsec"  + binning, "xsec*1000.",             "goff");  //xsec
    int nTruthTotal = tuple->Draw(yVar + ":" + xVar + ">>hTruth" + binning, "",                       "goff");  //total events
    int nAccTotal   = tuple->Draw(yVar + ":" + xVar + ">>hAcc"   + binning, fiducialCond,             "goff");  //accepted events

    //Fetch the maps
    TH2D* hWidth = (TH2D*)gROOT->FindObject("hWidth");
    TH2D* hXsec  = (TH2D*)gROOT->FindObject("hXsec");
    TH2D* hTruth = (TH2D*)gROOT->FindObject("hTruth");
    TH2D* hAcc   = (TH2D*)gROOT->FindObject("hAcc");

    hWidth->Divide(hTruth); //divide out the total number of events (which multiplies the width, xsec)
    hXsec->Divide(hTruth);

    //Declare output containers
    TString outfilename = "DMCrossSectionGraphs_"+medType+"_"+plotType;
    TFile* outfile = new TFile("output/"+outfilename+".root","recreate"); outfile->cd();

    TNtupleD* outtuple = new TNtupleD("xsecTuple", "xsecTuple", xVar + ":width:" + yVar + ":xsec_truth:xsec_acc:acc");

    TMultiGraph* mgAcc     = new TMultiGraph();
    TMultiGraph* mgXsec    = new TMultiGraph();
    TMultiGraph* mgFidXsec = new TMultiGraph();
    TMultiGraph* mgWidth   = new TMultiGraph();

    mgAcc->SetName("mgAcc");
    mgXsec->SetName("mgXsec");
    mgFidXsec->SetName("mgFidXsec");
    mgWidth->SetName("mgWidth");

    mgAcc->GetXaxis()->SetTitle(xTitle); mgXsec->GetXaxis()->SetTitle(xTitle); mgFidXsec->GetXaxis()->SetTitle(xTitle); mgWidth->GetXaxis()->SetTitle(xTitle);
    mgAcc->GetYaxis()->SetTitle("Acceptance"); mgXsec->GetYaxis()->SetTitle("#sigma x B [fb]"); mgFidXsec->GetYaxis()->SetTitle("#sigma_{fid} x B [fb]"); mgWidth->GetYaxis()->SetTitle("#Gamma / m_{Z'} [\%]");

    cout << "\n\n\n" << xVar << "\twidth\t" << yVar << "\txsec_truth\txsec_acc\tacc" << endl;

    //For TGraph2D outputs:
    vector<double> xAll, yAll, accAll, fidXsecAll, xsecAll, widthAll;

    for(int yIndex=1; yIndex<=hTruth->GetNbinsY(); yIndex++)
    {
        vector<double> acc;
        vector<double> xsec;
        vector<double> fidXsec;
        vector<double> width;
        vector<double> fill;
        vector<double> xVec;
               double  xVal, accBin, widthBin, xsecBin, fidXsecBin;

        double yVal = hTruth->GetYaxis()->GetBinCenter(yIndex);
        if(yVal<0) continue;
        else if(yVal<0.00001) yVal = 0.;

        for(int xIndex=1; xIndex<=hTruth->GetNbinsX(); xIndex++)
        {
            int nTruth = hTruth->GetBinContent(xIndex,yIndex);
            int nAcc   = hAcc->GetBinContent(xIndex,yIndex);
            if(nTruth<1 || nAcc<1) continue;

            xVal       = hTruth->GetXaxis()->GetBinCenter(xIndex);
            accBin     = (1.*nAcc)/nTruth;
            widthBin   = hWidth->GetBinContent(xIndex,yIndex);
            xsecBin    = hXsec->GetBinContent(xIndex,yIndex);
            fidXsecBin = xsecBin*accBin;

            xVec.push_back(xVal);
            acc.push_back(accBin);
            xsec.push_back(xsecBin);
            fidXsec.push_back(fidXsecBin);
            width.push_back(widthBin);

            //For the TGraph2Ds
            xAll.push_back(xVal);
            yAll.push_back(yVal);
            accAll.push_back(accBin);
            xsecAll.push_back(xsecBin);
            fidXsecAll.push_back(fidXsecBin);
            widthAll.push_back(widthBin);

            fill = {xVal,hWidth->GetBinContent(xIndex,yIndex),yVal,xsecBin,xsecBin*accBin,accBin};
            outtuple->Fill(&fill[0]);

            cout << TString::Format("%.4f",xVal)<<"\t"<<TString::Format("%.4f",widthBin)<<"\t"<<TString::Format("%.4f",yVal)<<"\t"<<TString::Format("%.4f",xsecBin)<<"\t"<<TString::Format("%.4f",fidXsecBin)<<"\t"<<TString::Format("%.4f",accBin) << endl;
        }
    
        if(xVec.size()==0) continue;

        outfile->cd();

        TGraph* graphAcc     = new TGraph(xVec.size(),&xVec[0],&acc[0]);
        TGraph* graphXsec    = new TGraph(xVec.size(),&xVec[0],&xsec[0]);
        TGraph* graphFidXsec = new TGraph(xVec.size(),&xVec[0],&fidXsec[0]);
        TGraph* graphWidth   = new TGraph(xVec.size(),&xVec[0],&width[0]);

        TString yString = TString::Format("%.4f",yVal);
        TString yStringNoDec = yString; yStringNoDec.ReplaceAll(".","p");
        TString yName = isFlippedScan ? "m_{Z'}" : isCouplingScan ? "g_{l}" : "m_{#chi}";
        TString yUnit = (isFlippedScan || !isCouplingScan) ? "TeV" : "";

        TString graphTitle = "";
        if(yIndex==1 || yIndex==hTruth->GetNbinsY()) graphTitle = yName + " = " + yString + " " + yUnit;

        graphAcc->SetName("graphAcc_"+yStringNoDec);
        graphXsec->SetName("graphXsec_"+yStringNoDec);
        graphFidXsec->SetName("graphFidXsec_"+yStringNoDec);
        graphWidth->SetName("graphWidth_"+yStringNoDec);

        graphAcc->SetTitle(graphTitle);
        graphXsec->SetTitle(graphTitle);
        graphFidXsec->SetTitle(graphTitle);
        graphWidth->SetTitle(graphTitle);

        graphAcc->GetXaxis()->SetTitle(mgAcc->GetXaxis()->GetTitle());
        graphXsec->GetXaxis()->SetTitle(mgXsec->GetXaxis()->GetTitle());
        graphFidXsec->GetXaxis()->SetTitle(mgFidXsec->GetXaxis()->GetTitle());
        graphWidth->GetXaxis()->SetTitle(mgWidth->GetXaxis()->GetTitle());
        graphAcc->GetYaxis()->SetTitle(mgAcc->GetYaxis()->GetTitle());
        graphXsec->GetYaxis()->SetTitle(mgXsec->GetYaxis()->GetTitle());
        graphFidXsec->GetYaxis()->SetTitle(mgFidXsec->GetYaxis()->GetTitle());
        graphWidth->GetYaxis()->SetTitle(mgWidth->GetYaxis()->GetTitle());

        mgAcc->Add(graphAcc);
        mgXsec->Add(graphXsec);
        mgFidXsec->Add(graphFidXsec);
        mgWidth->Add(graphWidth);

    }

    //Make TGraph2D versions of TMultiGraph outputs
    TGraph2D* g2Acc     = new TGraph2D("g2Acc"    ,"g2Acc"     ,xAll.size(),&xAll[0],&yAll[0],&accAll[0]);
    TGraph2D* g2Xsec    = new TGraph2D("g2Xsec"   ,"g2Xsec"    ,xAll.size(),&xAll[0],&yAll[0],&xsecAll[0]);
    TGraph2D* g2FidXsec = new TGraph2D("g2FidXsec","g2FidXsec" ,xAll.size(),&xAll[0],&yAll[0],&fidXsecAll[0]);
    TGraph2D* g2Width   = new TGraph2D("g2Width"  ,"g2Width"   ,xAll.size(),&xAll[0],&yAll[0],&widthAll[0]);

    //A map of the signal theory points
    TGraph* ptsMap = isFlippedScan ? new TGraph(xAll.size(),&yAll[0],&xAll[0]) : new TGraph(xAll.size(),&xAll[0],&yAll[0]);
    ptsMap->SetName("signalGrid"); ptsMap->GetXaxis()->SetTitle("m_{Z'} [TeV]"); ptsMap->GetYaxis()->SetTitle("g_{l}");
    ptsMap->SetLineWidth(0); ptsMap->SetMarkerStyle(5);

    outfile->cd();

    mgAcc->Write();
    mgXsec->Write();
    mgFidXsec->Write();
    mgWidth->Write();
    outtuple->Write();

    g2Acc->Write();
    g2Xsec->Write();
    g2FidXsec->Write();
    g2Width->Write();
    ptsMap->Write();

    outfile->Close();

    exit(0);
}
