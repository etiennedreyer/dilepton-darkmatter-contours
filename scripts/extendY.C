void extendY()
{
    vector<TString> CL = {"95","90"};

    for(int which = 0; which<2; which++)
    {
        TFile* f   = new TFile("output/DMExclusionCurve_vector_massmass_obs_CL"+CL[which]+".root","read");
        TGraph* up = (TGraph*)f->Get("upper_limit")->Clone();
        TGraph* dn = (TGraph*)f->Get("lower_limit")->Clone();
        f->Close();

        double upperBdyNew = 2.0;

        //construct new upper_limit
        vector<double> xNew = {};
        vector<double> yNew = {};

        bool skip = false;

        for(int i=0; i<up->GetN(); i++)
        {
            double xVal = up->GetX()[i];
            double yVal = up->GetY()[i];

            xNew.push_back(xVal);
            yNew.push_back(yVal);

            if(TMath::Abs(yVal - 1.6) < 0.00001)
            {
                if(skip) skip = false;
                else
                {
                    xNew.push_back(xVal);
                    yNew.push_back(upperBdyNew);

                    if(i+1<up->GetN())
                    {
                        xNew.push_back(up->GetX()[i+1]);
                        yNew.push_back(upperBdyNew);
                        skip = true;
                    }
                }
            }
        }

        TGraph* upNew = new TGraph(xNew.size(),&xNew[0],&yNew[0]);
                upNew->SetName("upper_limit");

        //construct new lower_limit
        xNew = {};
        yNew = {};

        for(int i=0; i<up->GetN(); i++)
        {
            double xVal = up->GetX()[i];
            double yVal = up->GetY()[i];

            xNew.push_back(xVal);
            yNew.push_back(yVal);

            if(TMath::Abs(yVal - 1.6) < 0.00001)
            {
                xNew.push_back(xVal);
                yNew.push_back(upperBdyNew);
            }
        }

        TGraph* dnNew = new TGraph(xNew.size(),&xNew[0],&yNew[0]);
                dnNew->SetName("lower_limit");

        TFile* fNew = new TFile("output/DMExclusionCurve_vector_massmass_obs_CL"+CL[which]+"_extendedY.root","recreate");
        upNew->Write();
        dnNew->Write();
        fNew->Close();
    }
}
