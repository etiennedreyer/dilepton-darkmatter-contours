#include <TStyle.h>
#include "TROOT.h"

vector<double> GetCrossings(TGraph* walk, TGraph* hit, TString medType, TString limitType, TString CLType, TString extension, bool isCouplingScan, bool isFlippedScan, bool doWidthOffset);

vector<double> GetCrossingsAlt(TGraph2D* xsecGraph, TGraph2D* widthGraph, double sliceVal, int nSteps, TString medType, TString limitType, TString CLType, TString extension, bool isCouplingScan, bool sliceX=false);

vector<vector<double>> SortPairs(vector<double>,vector<double>,double,bool isCouplingScan=false);

void getDMExclusionCurve(std::string medTypeString, std::string plotTypeString, std::string limitTypeString, std::string CLTypeString)
{
    TString medType   = medTypeString;   //"axial" or "vector"
    TString plotType  = plotTypeString;  //"massmass" or "couplingmass" or "effcouplingmass"
    TString limitType = limitTypeString; //"obs" or "exp"
    TString CLType    = CLTypeString;    //"95" or "90"
    if(CLType=="") CLType="95";
    bool isCouplingScan = (plotType=="couplingmass" || plotType=="effcouplingmass");
    bool isFlippedScan  = false && isCouplingScan;

    TString infilename = "DMCrossSectionGraphs_"+medType+"_"+plotType;

    if(plotType=="effcouplingmass")
    {
        if(medType=="vector")
        {
            cout << "effective coupling vs. mass plot not (yet) supported for vector mediator; quitting" << endl;
            exit(0);
        }
        else infilename = infilename.ReplaceAll("effcoupling","coupling"); //won't find the file!
    }

    ////////WARNING FOR DEBUGGING PURPOSES ONLY!///////
    bool doWidthOffset = false;
    ///////////////////////////////////////////////////

    TFile* inFile = new TFile("output/"+infilename+".root","read");
    if(!inFile)
    {
        cout << "file output/"+infilename+".root does not exist!" << endl;
        exit(0);
    }
    TMultiGraph* xsecMg = (TMultiGraph*)inFile->Get("mgFidXsec")->Clone();
    TGraph2D*    xsecG2 =    (TGraph2D*)inFile->Get("g2FidXsec")->Clone();

    TMultiGraph* widthMg = (TMultiGraph*)inFile->Get("mgWidth")->Clone();
    TGraph2D*    widthG2 =    (TGraph2D*)inFile->Get("g2Width")->Clone();

    vector<double> xVar_excl;        //The exclusion curve xVar = massZp for massmass, = g_l for couplingmass (isFlippedScan)
    vector<double> yVar_excl;        //The exclusion curve yVar = massDM for massmass, = g_l for couplingmass, = massZp for couplingmass (isFlippedScan), = sqrt(g_l * g_q) for eff(ective)couplingmass plots
    vector<double> crossingVals;     //Stores the crossing points of the xsec with the limit at each parameter value in the scan
           double  paramVal = -999.;

    //Scan parameters
    int nSlices = 200;
    double sliceMin = isFlippedScan ? xsecG2->GetXmin() : xsecG2->GetYmin();
    double sliceMax = isFlippedScan ? xsecG2->GetXmax() : xsecG2->GetYmax();

    //Loop over xsec graphs
    for(double sliceVal = sliceMin; sliceVal <= sliceMax; sliceVal += (sliceMax-sliceMin)/nSlices)
    {
        bool lastOne = (sliceVal + (sliceMax-sliceMin)/nSlices > sliceMax);
        /*
        if(((TGraph*)(xsecMg->GetListOfGraphs()->At(i)))->GetN()<1)
        {
            cout << "graph "  << ((TGraph*)(xsecMg->GetListOfGraphs()->At(i)))->GetName() << " is empty!" << endl;
            continue;
        }*/

        //TGraph* xsecGraph = (TGraph*)(xsecMg->GetListOfGraphs()->At(i));
        //TGraph* widthGraph = (TGraph*)(widthMg->GetListOfGraphs()->At(i));

        //paramVal = TString(TString(xsecGraph->GetName()).ReplaceAll("graphFidXsec_","").ReplaceAll("p",".")).Atof();

        TString extension = sliceVal==sliceMin ? ".pdf(" : lastOne ? ".pdf)" : ".pdf";   //For printing sanity check plots

        //Get the Zp masses corresponding to xsec-limit crossings
        //crossingVals = GetCrossings(xsecGraph, widthGraph, medType, limitType, CLType, extension, isCouplingScan, isFlippedScan, doWidthOffset);
        crossingVals = GetCrossingsAlt(xsecG2, widthG2, sliceVal, 5000, medType, limitType, CLType, extension, isCouplingScan, isFlippedScan);

        /*if(paramVal < 0.)
        {
            cout << "No parameter value found! Skipping this graph..." << endl;
        }
        else*/ if(isCouplingScan && crossingVals.size()==0)
        {
            cout << "No crossings found! You're probably below the edge of what can be covered by the limits; skipping this graph..." << endl;
        }
        else
        {
            //Append this row of points to top of exclusion curve
            for(int i=0; i<crossingVals.size(); i++)
            {
                /*if(!isFlippedScan)
                {*/
                    xVar_excl.push_back(crossingVals[i]);
                    yVar_excl.push_back(paramVal);
                /*}
                else
                {
                    xVar_excl.push_back(paramVal);
                    yVar_excl.push_back(crossingVals[i]);
                }*/             
            }
        }
    }

    //When there are more than one crossing per DM mass the graph gets all muddled up. It needs to be re-sorted
    double skew = isCouplingScan ? 20. : (medType=="vector") ? 25. : 1.;
    vector<vector<double>> sortedPairs = SortPairs(xVar_excl,yVar_excl,skew,isCouplingScan);

    //Pick up re-ordered points
    xVar_excl = sortedPairs[0];
    yVar_excl = sortedPairs[1];

    //Rescale y-axis for eff(ective)couplingmass plot
    if(plotType=="effcouplingmass")
    {
        for(int i=0; i<yVar_excl.size(); i++) yVar_excl[i] = TMath::Sqrt(yVar_excl[i]*0.1); //WARNING: hardcoded to g_q = 0.1
    }

    //The exclusion curve
    TGraph* graph_excl = new TGraph(yVar_excl.size(),&xVar_excl[0],&yVar_excl[0]);
    graph_excl->SetName("upper_limit");
    TCanvas* c = new TCanvas("can_excl","can_excl",800,600);
    if(!isCouplingScan)
    {
        graph_excl->GetXaxis()->SetLimits(0,4.1);
        graph_excl->GetYaxis()->SetRangeUser(0,1.6);
    }
    else
    {
        graph_excl->GetXaxis()->SetLimits(0.05,5.5);
        graph_excl->GetYaxis()->SetRangeUser(0.005,0.105);
    }
    graph_excl->Draw("APL");

    TGraph* graph_excl_old = 0;

    if(!isCouplingScan && limitType=="obs")
    {
        TFile* oldFile = new TFile("data/dilepton_dm_obsLimits_dec17_scenario_A2.root","read");
        graph_excl_old = (TGraph*)oldFile->Get("lower_limit")->Clone();
        graph_excl_old->Draw("PL same");
    }

    TString outfilename = "DMExclusionCurve_"+medType+"_"+plotType+"_"+limitType+"_CL"+CLType;

    if(doWidthOffset) outfilename += "_doWidthOffset";

    TFile* outFile = new TFile("output/"+outfilename+".root","recreate");
    c->Write();
    graph_excl->Write();
    if(graph_excl_old) graph_excl_old->Write();
    outFile->Close();

    exit(0);
}

vector<double> GetCrossings(TGraph* xsecGraph, TGraph* widthGraph, TString medType, TString limitType, TString CLType, TString extension, bool isCouplingScan, bool isFlippedScan, bool doWidthOffset)
{
    ////////WARNING FOR DEBUGGING PURPOSES ONLY!///////
    double percentWidthOffset = !doWidthOffset ? 0 : medType=="axial" ? -7. : medType=="vector" ? 1 : 0;
    ///////////////////////////////////////////////////

    double paramVal   = TString(TString(xsecGraph->GetName()).ReplaceAll("graphFidXsec_","").ReplaceAll("p",".")).Atof();
    TString paramName = isFlippedScan ? "m_{Z'}" : isCouplingScan ? "g_l" : "m_{#chi}";
    TString paramUnit = isFlippedScan || !isCouplingScan ? "TeV" : "";

    vector<double> limitVecX;
    vector<double> limitVecY;
    vector<double> diffVecY;
    vector<double> crossVecX;
    vector<double> crossVecY;

    //Fetch the TGraph2D storing limit information
    TFile* mapFile = new TFile("data/LimitInterpolator_CL"+CLType+".root","read");
    if(!mapFile)
    {
        cout << "file data/LimitInterpolator_CL"+CLType+".root does not exist!" << endl;
        exit(0);
    }

    TGraph2D* map = (TGraph2D*)mapFile->Get("limitMap_ll_inclSyst_"+limitType);//->Clone();

    double delta = 999.;
    double dy = 999;

    double xMin = xsecGraph->GetX()[0];
    double xMax = xsecGraph->GetX()[xsecGraph->GetN()-1];
    int nSteps  = 50000.;

    //Create a smoothly-sampled curve from the interpolated xsec limits
    for(double x=xMin; x<=xMax; x+=((xMax-xMin)/nSteps))
    {
        double y = xsecGraph->Eval(x);
        double mass = isFlippedScan ? paramVal : x;

        double limit = map->Interpolate(1000.*mass, !doWidthOffset ? widthGraph->Eval(x) : widthGraph->Eval(x)*(1+percentWidthOffset/100.));
        if(limit<1e-6) cout << "Limit interpolation failed!" << endl;
        limitVecX.push_back(x);
        limitVecY.push_back(limit);

        diffVecY.push_back(y - limit);
    }

    TGraph* limitGraph = new TGraph(limitVecX.size(),&limitVecX[0],&limitVecY[0]);
    limitGraph->SetLineColor(kRed);
    limitGraph->SetTitle("Obs dilepton limit, 139 fb^{-1}");

    TGraph* diffGraph = new TGraph(limitVecX.size(),&limitVecX[0],&diffVecY[0]);
    diffGraph->SetLineColor(kBlack);
    diffGraph->SetTitle("DM xsec - obs limit");

    //Extract intersections of DM xsec with limit
    for(int i=0; i < diffGraph->GetN() - 1; i++)
    {
        //Difference flips sign
        bool isupcross = (diffGraph->GetY()[i] > 0) && (diffGraph->GetY()[i+1] < 0);
        bool isdncross = (diffGraph->GetY()[i] < 0) && (diffGraph->GetY()[i+1] > 0);

        if(isupcross || isdncross)
        {
            //Push back coords of crossing point
            double crossingX = (diffGraph->GetX()[i]  + diffGraph->GetX()[i+1] )/2.;
            double crossingY = limitGraph->Eval(crossingX);

            crossVecX.push_back(crossingX);
            crossVecY.push_back(crossingY);

            TString xVarName = isFlippedScan ? "coupling" : "massZp";
            TString yVarName = isFlippedScan ? "massZp"   : isCouplingScan ? "coupling" : "massDM";
            cout << "Found crossing at (" << xVarName << "," << yVarName << ",xsec) = (" <<  crossingX << ", " << paramVal << ", " << crossingY << ") with delta = " << diffGraph->Eval(crossingX) << endl;
        }
    }

    //Sanity-checking plots!//
    TGraph* crossingGraph = new TGraph(crossVecX.size(),&crossVecX[0],&crossVecY[0]);
    crossingGraph->SetMarkerStyle(29);
    crossingGraph->SetMarkerSize(1.);
    crossingGraph->SetMarkerColor(kGreen);
    TString tag = xsecGraph->GetName();
    TCanvas* c = new TCanvas("can_"+tag,"can_"+tag,800,600);
    //gPad->SetLogy();
    //xsecGraph->Draw("ALP");
    xsecGraph->SetLineWidth(1.);
    xsecGraph->SetLineColor(kBlack);
    xsecGraph->SetMarkerStyle(20);
    xsecGraph->SetMarkerSize(0.5);
    xsecGraph->SetTitle(medType + " Z'_{DM} (" + paramName + " = " + TString::Format("%.4f",paramVal) + " " + paramUnit + ")");
    if(!isCouplingScan)
    {
        xsecGraph->GetXaxis()->SetLimits(medType=="axial" ? 3 : 0.3 ,medType=="axial" ? 4.5 : 2.5);
        xsecGraph->GetHistogram()->SetMinimum(0.01);
        xsecGraph->GetHistogram()->SetMaximum(medType=="axial" ? 0.1 : 5);
        xsecGraph->GetYaxis()->SetRangeUser(0.01,medType=="axial" ? 0.1 : 5);
        //xsecGraph->GetYaxis()->SetRangeUser(0.01,10.);
    }
    else
    {
        xsecGraph->GetYaxis()->SetRangeUser(0.01,10);
        gPad->SetLogy();
    }
    TLegend l(0.5,0.6,0.85,0.85);
    l.SetLineWidth(0);
    l.AddEntry(xsecGraph,xsecGraph->GetTitle());
    l.AddEntry(limitGraph);
    xsecGraph->SetTitle("");
    xsecGraph->Draw("ALP");
    limitGraph->Draw("L same");
    crossingGraph->Draw("same P");
    l.Draw("same");
    //if(medType=="vector") extension = TString(xsecGraph->GetName()).Contains("0p05") ? ".pdf(" : TString(xsecGraph->GetName()).Contains("1p60") ? ".pdf)" : ".pdf";
    if(!doWidthOffset) c->Print("output/can_graphFidXsec_sanityCheck_"+medType+"_"+limitType+"_CL"+CLType+extension,"pdf");
    //c->Print("output/can_graphFidXsec_sanityCheck_"+medType+"_"+limitType+"_CL"+CLType+"_mDM_"+massDM+".root","root");
    //c->Print("can_graphFidXsec_sanityCheck_"+TString(TString(xsecGraph->GetName()).ReplaceAll("graphFidXsec_","").ReplaceAll("p","."))+".root","root");
    //////////////////////////

    //cout << "Could NOT find crossing for " << xsecGraph->GetName() << "!" << endl;

    mapFile->Close();
    return crossVecX;
}

vector<double> GetCrossingsAlt(TGraph2D* xsecG2, TGraph2D* widthG2, double sliceVal, int nSteps, TString medType, TString limitType, TString CLType, TString extension, bool isCouplingScan, bool sliceX)
{
    TString paramName = sliceX                    ? "m_{Z'}" : isCouplingScan ? "g_l" : "m_{#chi}";
    TString paramUnit = sliceX || !isCouplingScan ? "TeV"    : "";

    vector<double> xsecVecX, xsecVecY;
    vector<double> limitVecX;
    vector<double> limitVecY;
    vector<double> diffVecY;
    vector<double> crossVecX;
    vector<double> crossVecY;

    //Fetch the TGraph2D storing limit information
    TFile* mapFile = new TFile("data/LimitInterpolator_CL"+CLType+".root","read");
    if(!mapFile)
    {
        cout << "file data/LimitInterpolator_CL"+CLType+".root does not exist!" << endl;
        exit(0);
    }

    TGraph2D* map = (TGraph2D*)mapFile->Get("limitMap_ll_inclSyst_"+limitType);//->Clone();

    double delta = 999.;
    double dy = 999;

    double sMin = sliceX ? xsecG2->GetYmin() : xsecG2->GetXmin();
    double sMax = sliceX ? xsecG2->GetYmax() : xsecG2->GetXmax();

    //Create a smoothly-sampled curve from the interpolated xsec limits
    for(double s=sMin; s<=sMax; s+=((sMax-sMin)/nSteps))
    {
        double mass  = sliceX ? sliceVal : s;
        double param = sliceX ? s        : sliceVal;
        double xsec  =  xsecG2->Interpolate(mass,param); if(xsec<1e-9) continue;
        double width = widthG2->Interpolate(mass,param);
        double limit =     map->Interpolate(mass*1000.,width);

        xsecVecX.push_back(s); xsecVecY.push_back(xsec);

        if(limit<1e-6) cout << "WARNING: Limit interpolation failed for (1000*mass,width) = (" << 1000*mass << ", " << width << ")" << endl;
        else
        {
            limitVecX.push_back(s); 
            limitVecY.push_back(limit);
            diffVecY.push_back(xsec - limit);
        }
    }

    TGraph* limitGraph = new TGraph(limitVecX.size(),&limitVecX[0],&limitVecY[0]);
    limitGraph->SetLineColor(kRed);
    limitGraph->SetTitle("Obs dilepton limit, 139 fb^{-1}");

    TGraph* diffGraph = new TGraph(limitVecX.size(),&limitVecX[0],&diffVecY[0]);
    diffGraph->SetLineColor(kBlack);
    diffGraph->SetTitle("DM xsec - obs limit");

    //Extract intersections of DM xsec with limit
    for(int i=0; i < diffGraph->GetN() - 1; i++)
    {
        //Difference flips sign
        bool isupcross = (diffGraph->GetY()[i] > 0) && (diffGraph->GetY()[i+1] < 0);
        bool isdncross = (diffGraph->GetY()[i] < 0) && (diffGraph->GetY()[i+1] > 0);

        if(isupcross || isdncross)
        {
            //Push back coords of crossing point
            double crossingX = (diffGraph->GetX()[i] + diffGraph->GetX()[i+1] )/2.;
            double crossingY = limitGraph->Eval(crossingX);

            crossVecX.push_back(crossingX);
            crossVecY.push_back(crossingY);

            TString xVarName = sliceX ? "coupling" : "massZp";
            TString yVarName = sliceX ? "massZp"   : isCouplingScan ? "coupling" : "massDM";
            cout << "Found crossing at (" << xVarName << "," << yVarName << ",xsec) = (" <<  crossingX << ", " << sliceVal << ", " << crossingY << ") with delta = " << diffGraph->Eval(crossingX) << endl;
        }
    }

    //Sanity-checking plots!//
    TString sliceString = TString::Format("%.4f",sliceVal);
    TString tag = sliceX ? "m_{Z'} = " + sliceString + " TeV" : isCouplingScan ? "g_{l} = " + sliceString : "m_{#chi} = " + sliceString + " TeV";

    TCanvas* c = new TCanvas("can_"+tag,"can_"+tag,800,600);

    TGraph* crossingGraph = new TGraph(crossVecX.size(),&crossVecX[0],&crossVecY[0]);
    crossingGraph->SetMarkerStyle(29);
    crossingGraph->SetMarkerSize(1.);
    crossingGraph->SetMarkerColor(kGreen);
    //gPad->SetLogy();

    TGraph* xsecGraph = new TGraph(xsecVecX.size(),&xsecVecX[0],&xsecVecY[0]);
    xsecGraph->SetLineWidth(1.);
    xsecGraph->SetLineColor(kBlack);
    xsecGraph->SetMarkerStyle(20);
    xsecGraph->SetMarkerSize(0.5);
    xsecGraph->SetTitle(medType + " Z'_{DM} (" + paramName + " = " + TString::Format("%.4f",sliceVal) + " " + paramUnit + ")");
    if(!isCouplingScan)
    {
        xsecGraph->GetXaxis()->SetLimits(medType=="axial" ? 3 : 0.3 ,medType=="axial" ? 4.5 : 2.5);
        xsecGraph->GetHistogram()->SetMinimum(0.01);
        xsecGraph->GetHistogram()->SetMaximum(medType=="axial" ? 0.1 : 5);
        xsecGraph->GetYaxis()->SetRangeUser(0.01,medType=="axial" ? 0.1 : 5);
        //xsecGraph->GetYaxis()->SetRangeUser(0.01,10.);
    }
    else
    {
        xsecGraph->GetYaxis()->SetRangeUser(0.01,10);
        gPad->SetLogy();
    }

    TLegend l(0.5,0.6,0.85,0.85);
    l.SetLineWidth(0);
    l.AddEntry(xsecGraph,xsecGraph->GetTitle());
    l.AddEntry(limitGraph);

    xsecGraph->SetTitle("");
    xsecGraph->Draw("ALP");
    limitGraph->Draw("L same");
    crossingGraph->Draw("same P");
    l.Draw("same");
    //if(medType=="vector") extension = TString(xsecGraph->GetName()).Contains("0p05") ? ".pdf(" : TString(xsecGraph->GetName()).Contains("1p60") ? ".pdf)" : ".pdf";
    c->Print("output/can_graphFidXsec_sanityCheck_"+medType+"_"+limitType+"_CL"+CLType+extension,"pdf");
    //c->Print("output/can_graphFidXsec_sanityCheck_"+medType+"_"+limitType+"_CL"+CLType+"_mDM_"+massDM+".root","root");
    //c->Print("can_graphFidXsec_sanityCheck_"+TString(TString(xsecGraph->GetName()).ReplaceAll("graphFidXsec_","").ReplaceAll("p","."))+".root","root");
    //////////////////////////

    mapFile->Close();
    return crossVecX;
}


vector<vector<double>> SortPairs(vector<double> x, vector<double> y, double skew, bool isCouplingScan)
{
    int round = 0;

    while(round < x.size())
    {
        int    i_min = round;
        double x_min = x[round];
        double y_min = y[round];
        double dr_min = 1e9;

        for(int i=round; i<x.size(); i++)
        {
            double dx = (round == 0) ? x[i] : x[i] - x[round-1];
            double dy = (round == 0) ? y[i] : y[i] - y[round-1];
            double dr = TMath::Sqrt(pow(dx*skew,2) + pow(dy,2));
            //skew is the amount by which to stretch measurements of distance in x-direction. Must be tuned by trial and error to get desired ordering!

            bool isSmallerX = (x[i] < x_min);
            bool isSmallerY = (y[i] < y_min);
            bool isCloserR = dr < dr_min;

            bool isBetter = false;
            if(round == 0) isBetter = isCouplingScan ? isSmallerX && isCloserR : isSmallerY && isCloserR;     //Ensures first point is in lower left corner
            else           isBetter = (isCloserR);                                                            //Otherwise next point is just closest one (according to skewed mesurement).

	    if(isBetter) //Update best candidate for next point
	    {
		i_min =   i;
		x_min = x[i];
		y_min = y[i];
                dr_min = dr;
            }          
        }

        //Swap this element with the decided next point
        x[i_min] = x[round];
        y[i_min] = y[round];
        x[round] = x_min;
        y[round] = y_min;

        round++;
    }

    vector<vector<double>> sortedPairs;
    sortedPairs.push_back(x);
    sortedPairs.push_back(y);
    return sortedPairs;
}
