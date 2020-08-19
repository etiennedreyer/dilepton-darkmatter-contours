void getDMCrossSectionGraphs(std::string medTypeString, std::string plotTypeString)
{
    TString medType  = medTypeString;  //"axial" or "vector"
    TString plotType = plotTypeString; //"massmass" or "couplingmass"
    bool isCouplingScan = (plotType=="couplingmass");
    bool isFlippedScan  = true && isCouplingScan;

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

    TString binning = isFlippedScan ? "(1000,0.0001,0.1001,4850,0.150.,5.)" : isCouplingScan ? "(4850,0.150.,5.,1000,0.0001,0.1001)" : "(4850,0.150.,5.,33,-0.025,1.625)";//"(350,2.,5.5,340,0,1.7)";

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
    vector<double> xAll, yAll, xsecAll;

    for(int yIndex=1; yIndex<=hTruth->GetNbinsY(); yIndex++)
    {
        vector<double> acc;
        vector<double> xsec;
        vector<double> fidXsec;
        vector<double> width;
        vector<double> fill;
        vector<double> xVec;
               double  yVal = -999.;
               double  xVal, accBin, widthBin, xsecBin, fidXsecBin;

        for(int xIndex=1; xIndex<=hTruth->GetNbinsX(); xIndex++)
        {
            int nTruth = hTruth->GetBinContent(xIndex,yIndex);
            int nAcc   = hAcc->GetBinContent(xIndex,yIndex);
            if(nTruth<1 || nAcc<1) continue;

            xVal       = hTruth->GetXaxis()->GetBinCenter(xIndex);
            yVal       = hTruth->GetYaxis()->GetBinCenter(yIndex);
            accBin     = (1.*nAcc)/nTruth;
            widthBin   = hWidth->GetBinContent(xIndex,yIndex);
            xsecBin    = hXsec->GetBinContent(xIndex,yIndex);
            fidXsecBin = xsecBin*accBin;

            xVec.push_back(xVal);
            acc.push_back(accBin);
            xsec.push_back(xsecBin);
            fidXsec.push_back(fidXsecBin);
            width.push_back(widthBin);

            fill = {xVal,hWidth->GetBinContent(xIndex,yIndex),yVal,xsecBin,xsecBin*accBin,accBin};
            outtuple->Fill(&fill[0]);

            cout << TString::Format("%.4f",xVal)<<"\t"<<TString::Format("%.4f",widthBin)<<"\t"<<TString::Format("%.4f",yVal)<<"\t"<<TString::Format("%.4f",xsecBin)<<"\t"<<TString::Format("%.4f",fidXsecBin)<<"\t"<<TString::Format("%.4f",accBin) << endl;

        }

        if(yVal<0) continue;
        else if(yVal<0.00001) yVal = 0.;

        //For the TGraph2Ds
        xAll.push_back(xVal);
        yAll.push_back(yVal);
        xsecAll.push_back(xsecBin);
        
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
    TGraph2D* g2Xsec = new TGraph2D("g2Xsec","g2Xsec",xAll.size(),&xAll[0],&yAll[0],&xsecAll[0]);

    outfile->cd();

    mgAcc->Write();
    mgXsec->Write();
    mgFidXsec->Write();
    mgWidth->Write();
    outtuple->Write();

    g2Xsec->Write();

    outfile->Close();

    exit(0);
}
