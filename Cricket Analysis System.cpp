
#include<iostream>
using namespace std;


void BatsmanComfort();
void  maximize_run();


int main()
{

    int  choice;
    cout << "\n===== Cricket Analysis System =====\n";
    cout << "1. Analyze batsman's comfortable/uncomfortable lengths\n";
    cout << "0. Find maximum expected runs based on risk capacity\n";
    cout << "Enter your choice (0 or 1): ";
    while (true)
    {

        cin>>choice;
        if(choice==0 ||choice==1)
        {
            break;
        }
        else
            cout<<endl<<"Invalid input! Enter 0 or 1 again:  : ";
    }


    if (choice==1)
    {
        BatsmanComfort();
    }
    else if (choice==0)
    {
        maximize_run();
    }



    return 0;
}



void  maximize_run()
{

    int n,capacity;
    cout << "\nEnter the number of bowling length types to analyze: ";
    cin>>n;

    cout << "Enter maximum risk capacity allowed: ";
    cin>>capacity;

    float length[n],risk[n],run[n],run_per_risk[n];

    cout << "\nLength Codes:\n";
    cout << "0 = Bouncer\n";
    cout << "1 = Short\n";
    cout << "2 = Good Length\n";
    cout << "3 = Full Length\n";
    cout << "4 = Yorker\n";
    cout << "5 = Full Toss\n\n";

    cout << "\nEnter data for each bowling length:\n";
    cout << "(Length_Number  Risk  Expected_Run)\n\n";
    cout << "Example: 2 10 25\n\n";
    cout<<endl<<"Length\tRisk\tRun\n";
    for(int i=0; i<n; ++i)
    {
        cin>>length[i]>>risk[i]>>run[i];
        run_per_risk[i]=run[i]/risk[i];
    }


    int maX;
    for(int i=0; i<n-1; ++i)
    {
        maX=i;
        for(int j=i+1; j<n; ++j)
        {
            if(run_per_risk[maX]<run_per_risk[j])
            {
                maX=j;
            }

        }
        if (maX!=i)
        {
            swap(run_per_risk[maX],run_per_risk[i]);
            swap(run[maX],run[i]);
            swap(risk[maX],risk[i]);
            swap(length[maX],length[i]);
        }
    }


    float total=0;
    float total_run=0;
    for(int i=0; i<n; ++i)
    {
        if(total+risk[i]<=capacity)
        {
            total+=risk[i];
            total_run+=run[i];
        }
        else
        {
            total_run+= (capacity-total)*run_per_risk[i];
            break;
        }

    }


    cout << "\n=================================\n";
    cout << "Maximum Expected Run = " << total_run << endl;
    cout << "=================================\n";

}




void BatsmanComfort()
{

    int n;
    cout << "\nEnter total number of balls faced: ";
    cin>>n;
    int ball[n],length[n],run[n];

    cout << "\nLength Codes:\n";
    cout << "0 = Bouncer\n";
    cout << "1 = Short\n";
    cout << "2 = Good Length\n";
    cout << "3 = Full Length\n";
    cout << "4 = Yorker\n";
    cout << "5 = Full Toss\n";

    cout << "\nEnter information for each ball:\n";
    cout << "(Ball_Number  Length_Code  Runs_Scored)\n\n";
    cout << "Example: 1 3 4\n";

    cout<<"\nBall\tLength\tRuns\n";

    for(int i=0; i<n; ++i)
    {

        cin>>ball[i]>>length[i]>>run[i];
        if(length[i] < 0 || length[i] > 5)
        {
            cout << "Invalid length code! Please enter a value between 0 and 5.\n";
            i--;
            continue;
        }
    }



    int total_run[6]= {0},total_ball[6]= {0},strike_rate[6]= {0},len[6]= {-1,-1,-1,-1,-1,-1},dotball[6]= {0},boundary[6]= {0};
    float score[6]= {0},average[6]= {0};


    for(int i=0; i<n; ++i)
    {
        total_run[length[i]]+=run[i];
        total_ball[length[i]]++;
        len[length[i]]=length[i];
        if (run[i]==0)
            dotball[length[i]]++;
        else if (run[i]==4 || run[i]==6)
            boundary[length[i]]++;
    }



    for(int i=0; i<6; ++i)
    {
        if(total_ball[i] != 0)
        {
            average[i]=(float)total_run[i]/total_ball[i];
            strike_rate[i]=average[i]*100;
            score[i]= ((2*average[i])+  ((float)boundary[i]/total_ball[i]) - ((float)dotball[i]/total_ball[i]));
        }
    }


    for(int i=0; i<6-1; ++i)
    {
        for(int j=0; j<6-1-i; ++j)
        {
            if(score[j]<score[j+1])
            {
                swap(score[j],score[j+1]);
                swap(strike_rate[j],strike_rate[j+1]);
                swap(len[j],len[j+1]);
                swap(average[j],average[j+1]);
                swap(dotball[j],dotball[j+1]);
                swap(boundary[j],boundary[j+1]);
                swap(total_run[j],total_run[j+1]);
                swap(total_ball[j],total_ball[j+1]);
            }
        }
    }



    cout<<"\nlength\t\ttotal_ball\ttotal_run\tstrike_rate\tdotball\tboundary\tscore"<<endl<<endl;
    for(int i=0; i<6; ++i)
    {

        if(len[i]==0)
        {
            cout<<"Bouncer\t\t"<<total_ball[i]<<"\t\t"<<total_run[i]<<"\t\t"<<strike_rate[i]<<"\t\t"<<dotball[i]<<"\t"<<boundary[i]<<"\t\t"<<score[i]<<endl<<endl;
        }
        else if (len[i]==1)
            cout<<"Short\t\t"<<total_ball[i]<<"\t\t"<<total_run[i]<<"\t\t"<<strike_rate[i]<<"\t\t"<<dotball[i]<<"\t"<<boundary[i]<<"\t\t"<<score[i]<<endl<<endl;
        else if (len[i]==2)
            cout<<"Good\t\t"<<total_ball[i]<<"\t\t"<<total_run[i]<<"\t\t"<<strike_rate[i]<<"\t\t"<<dotball[i]<<"\t"<<boundary[i]<<"\t\t"<<score[i]<<endl<<endl;
        else if (len[i]==3)
            cout<<"Full\t\t"<<total_ball[i]<<"\t\t"<<total_run[i]<<"\t\t"<<strike_rate[i]<<"\t\t"<<dotball[i]<<"\t"<<boundary[i]<<"\t\t"<<score[i]<<endl<<endl;
        else if (len[i]==4)
            cout<<"Yorker\t\t"<<total_ball[i]<<"\t\t"<<total_run[i]<<"\t\t"<<strike_rate[i]<<"\t\t"<<dotball[i]<<"\t"<<boundary[i]<<"\t\t"<<score[i]<<endl<<endl;
        else if (len[i]==5)
            cout<<"FullToss\t"<<total_ball[i]<<"\t\t"<<total_run[i]<<"\t\t"<<strike_rate[i]<<"\t\t"<<dotball[i]<<"\t"<<boundary[i]<<"\t\t"<<score[i]<<endl<<endl;
    }



    if(len[0]==0)
        cout << "\nMost Comfortable Length for the Batsman: Bouncer\n";
    else if (len[0]==1)
        cout << "\nMost Comfortable Length for the Batsman: Short\n";
    else if (len[0]==2)
        cout << "\nMost Comfortable Length for the Batsman: Good Length\n";
    else if (len[0]==3)
        cout << "\nMost Comfortable Length for the Batsman: Full\n";
    else if (len[0]==4)
        cout << "\nMost Comfortable Length for the Batsman: Yorker\n";
    else if (len[0]==5)
        cout << "\nMost Comfortable Length for the Batsman: Full Toss\n";

    cout<<endl;


    for(int i=5; i>=0; --i)
    {
        if (len[i]!=-1)
        {
            if(len[i]==0)
                cout << "Least Comfortable Length for the Batsman: Bouncer\n";
            else if (len[i]==1)
                cout << "Least Comfortable Length for the Batsman: Short \n";

            else if (len[i]==2)
                cout << "Least Comfortable Length for the Batsman: Good Length\n";
            else if (len[i]==3)
                cout << "Least Comfortable Length for the Batsman: Full\n";
            else if (len[i]==4)
                cout << "Least Comfortable Length for the Batsman: Yorker\n";
            else if (len[i]==5)
                cout << "Least Comfortable Length for the Batsman: Full Toss\n";

            break;
        }
    }

}
