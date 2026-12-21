//My Coding
// #include <iostream>
// #include <cstdlib>
// #include <ctime>


// using namespace std;

// struct stPlayGameInfor
// {
//     int PlayerChoice = 0;
//     int Computer = 0;
// };

// enum enPlayRole { Paper = 1, Stone = 2, Sesor = 3 };
// enum enRoundWinner{Draw = 0,PlayerWin = 1, ComputerWin = 2};

    
    


// int ReadHowManyGame()
// {
//     int ReadNumberOfRound = 0;
//     cout << "How many rounds 1 to 10 ..?? ";
//     cin >> ReadNumberOfRound;
//     return ReadNumberOfRound;
// }


// stPlayGameInfor ReadPlayerChoice(stPlayGameInfor Game)
// {
//     cout << "Your Choice: [1]:Paper [2]:Stone [3]:Sesor ? ";
//     cin >> Game.PlayerChoice;
//     return Game;
// }


// stPlayGameInfor GetComputerChoice(stPlayGameInfor Game)
// {
//     Game.Computer = rand() % 3 + 1;
//     return Game;
// }




// enRoundWinner RolOfGame(stPlayGameInfor Game)
// {

//     if (Game.PlayerChoice == Game.Computer)
//         return Draw;

//     if ( (Game.PlayerChoice == Paper && Game.Computer == Stone) ||
//          (Game.PlayerChoice == Stone && Game.Computer == Sesor) ||
//          (Game.PlayerChoice == Sesor && Game.Computer == Paper) )
//         return PlayerWin;


//     return ComputerWin;
// }


// void PrintResultOfround(enRoundWinner Winner)
// {       int PlaerwinT=1;
//     if (Winner == Draw)
//     {
//         cout << "\033[33m";
//         cout << "The Round Winner:[No Winner]\n";
        
//     }
//     else if (Winner == PlayerWin)
//     {
//         cout << "\033[32m"; 
//         cout << "The Round Winner:[Player]\n";
//         cout << "\a";     
//     }
//     else 
//     {
//         cout << "\033[31m"; 
//         cout << "The Round Winner:[Computer]\n";
//         cout << "\a";      
//     }

//     cout << "\033[0m"; 
// }



// void StartGame()
// {
//     int NumberOfRounds = ReadHowManyGame();
//     int Counter = 1;

//     stPlayGameInfor Game;
//     enRoundWinner winneer;

//     do
//     {
//         cout << "\nRound [" << Counter << "] begins:\n\n";

//         Game = ReadPlayerChoice(Game);
//         Game = GetComputerChoice(Game);

//         cout<<endl;
        
//         cout<<"______________Round["<<Counter<<"]____________"<<endl;
//         cout << "Player Choice   : " << Game.PlayerChoice << endl;
//         cout << "Computer Choice : " << Game.Computer<<endl ;
            
//         winneer = RolOfGame(Game);
//         PrintResultOfround(winneer);

        
//         cout<<"__________________________________\n";
//         Counter++;

//     } while (Counter <= NumberOfRounds);


// }



// void PrinTheFinalResult(int Counter)
// {
// cout<<"_______________________________________________________________________________________"<<endl;
// cout<<"                                +++ G a m e O v e r +++"<<endl;
// cout<<"_______________________________________________________________________________________"<<endl;
// cout<<"_____________________________________[Game Result]______________________________________"<<endl;

// cout<<"Game Round             : \n";
// cout<<"Player1 won times      : \n";
// cout<<"Computer won times     : \n";
// cout<<"Drow  times            : \n";
// cout<<"Final Winner           : \n";
// cout<<"_______________________________________________________________________________________"<<endl;


// }



// int main()
// {
//     srand(time(0));

    
//     StartGame();

//     return 0;
// }

//============================================================














//The  Costimized code of the Prof
#include<iostream>
#include <cstdlib>
#include<ctime>
using namespace std;




enum  enGameChoice{Stone = 1,Paper=2,Scissors=3};

enum enWinner{Plaer1=1,Computer=2,Draw=3};

struct stRoundInfo
{
    short RoundNumber=0;
    enGameChoice Plaer1Choice;
    enGameChoice Computer2Choice;
    enWinner Winner;
    string Winnername;
};


struct stGameResults 
{
   
    short GameRounds=0;
    short Plaer1WinTimes=0;
    short Computer2WinTimes=0;
    short DrawTimes=0;
    enWinner GameWinner;
    string WinnerName="";


};
void SetWinnerScreenColor(enWinner Winner)
{
    switch(Winner)
    {
        case enWinner::Plaer1:
            system("color 2F");//turn screen to green
            break;

        case enWinner::Computer:
            system("color 4F");//turn screen to Red
            cout<<"\a";
            break;


        default:
            system("color 6F");//turn screen to Yellow
          
    
    }
}
string Tabs(short NumberOfTabs)
{
   string t ="";
   for(int i=1; i <= NumberOfTabs ;i++)
   {
    t = t +'\t';
    
   }

   return t;
}
void ShowFinalGameResults(stGameResults GameResults)
{
  cout<<Tabs(2)<<"--------------------[Game Results]--------------------\n\n";
  cout<<Tabs(2)<<"Game Rounds :" <<GameResults.GameRounds<<endl;
  cout<<Tabs(2)<<"Player1 Won Times :" <<GameResults.Plaer1WinTimes<<endl;
  cout<<Tabs(2)<<"Computer Won Times :" <<GameResults.Computer2WinTimes<<endl;
  cout<<Tabs(2)<<"Draw Times  :" <<GameResults.DrawTimes<<endl;
  cout<<Tabs(2)<<"Final Winner :" <<GameResults.WinnerName<<endl;
  SetWinnerScreenColor(GameResults.GameWinner);
} 
void showGameOverscreen()
{
      cout<<Tabs(2)<<"--------------------------------------------------------------\n\n";
      cout<<Tabs(2)<<"                         +++ G a m e O v e r +++\n";
      cout<<Tabs(2)<<"--------------------------------------------------------------\n\n";
}

short ReadHowManyRounds()
{
    short GameRounds=1;
    
    do
    {
         cout<<"How many Rounds 1 to 10\n";
         cin>>GameRounds;
    } 
    while (GameRounds < 1 || GameRounds >10);

    return GameRounds;
    
}


enGameChoice ReadPlayerChoice()
{
    short Choice;

    do
    {
          cout<<"\n Your Choice: [1]:Stone, [2]:Paper, [3]:Scissors?";
          cin>>Choice;

    }while (Choice < 1 || Choice >3);

    return(enGameChoice)Choice;
   
    
}

int RandomNumber(int From,int To)
{

    return  rand() % (To - From + 1) + From;
}

enGameChoice  GetComputerChoice()
{
    return (enGameChoice)RandomNumber(1,3);
}


enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{

    if(RoundInfo.Plaer1Choice == RoundInfo.Computer2Choice)
             return enWinner::Draw;

    switch (RoundInfo.Plaer1Choice)
    {  
    case enGameChoice::Stone:
           return(RoundInfo.Computer2Choice == enGameChoice::Paper)? enWinner::Computer : enWinner::Plaer1;
    case enGameChoice::Paper:
           return(RoundInfo.Computer2Choice ==enGameChoice::Scissors)? enWinner::Computer :enWinner::Plaer1;
    case enGameChoice::Scissors:
           return(RoundInfo.Computer2Choice == enGameChoice::Stone)? enWinner::Computer: enWinner::Plaer1;


    default:
        return enWinner::Draw;

    }



}


enWinner WhoWonTheGame(short Plaer1WinTimes ,short Computer2WinTimes)
{
    if (Plaer1WinTimes > Computer2WinTimes)return enWinner::Plaer1;
    else if(Computer2WinTimes > Plaer1WinTimes)return enWinner::Computer;
    else return enWinner::Draw;

}

string WinnerName(enWinner Winner)

{
    string arrWinnerName[3] ={"Plaer1","Computer","No Winner (Draw)"};
    return arrWinnerName[Winner - 1];
}
stGameResults FillGameResults(int GameRounds,short Plaer1WinTimes,short Computer2WinTimes,short DrawTimes)
{
    stGameResults GameResultss;

    GameResultss.GameRounds = GameRounds;
    GameResultss.Plaer1WinTimes=Plaer1WinTimes;
    GameResultss.Computer2WinTimes=Computer2WinTimes;
    GameResultss.DrawTimes = DrawTimes;
    GameResultss.GameWinner= WhoWonTheGame(Plaer1WinTimes,Computer2WinTimes);
    GameResultss.WinnerName=WinnerName(GameResultss.GameWinner);

    return GameResultss;


}

string ChoiceName(enGameChoice Choice)
{
   string arrGameChoice [3] ={"Stone","Paper","Scissors"};
   return arrGameChoice[Choice -1];
}

void PrintRoundResult(stRoundInfo RoundInfo)
{
      cout<<"________________Round [" <<RoundInfo.RoundNumber<<"]________________\n\n";
      cout<<"Plaer1 Choice    :"<<ChoiceName(RoundInfo.Plaer1Choice)<<endl;
      cout<<"Computer2 Choice :"<<ChoiceName(RoundInfo.Computer2Choice)<<endl;
      cout<<"Round Winner     :["<<RoundInfo.Winnername<<"]\n";
      cout<<"________________________________________\n"<<endl;

}

stGameResults PlayGame(short HowManyRounds)
{
       stRoundInfo RoundInfo;

       short Plaer1WinTimes =0,Computer2WinTimes=0,DrawTimes=0;

       for(short GameRounds=1;GameRounds <=HowManyRounds;GameRounds++)
       {
        cout<<"\nRound ["<<GameRounds <<"] begins: \n";
        RoundInfo.RoundNumber = GameRounds;
        RoundInfo.Plaer1Choice= ReadPlayerChoice();
        RoundInfo.Computer2Choice =GetComputerChoice();
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.Winnername = WinnerName(RoundInfo.Winner);

        if(RoundInfo.Winner == enWinner::Plaer1)
                Plaer1WinTimes++;
        else if (RoundInfo.Winner == enWinner::Computer)
                Computer2WinTimes++;
        else
                DrawTimes++;


                PrintRoundResult(RoundInfo);
       }

    //    return{HowManyRounds,Plaer1WinTimes,Computer2WinTimes,DrawTimes,
    //     WhoWonTheGame(Plaer1WinTimes,Computer2WinTimes),
    //     WinnerName(WhoWonTheGame(Plaer1WinTimes,Computer2WinTimes))};
      return FillGameResults(HowManyRounds,Plaer1WinTimes,Computer2WinTimes,DrawTimes);
}
void ResetScreen()
{
   system("cls");
   system("color 0F");
}
void StartGame()
{
       char PlayAgain ='Y';  
        
       do
       {
       ResetScreen();

       stGameResults GameResults = PlayGame(ReadHowManyRounds());       
       showGameOverscreen();
       ShowFinalGameResults(GameResults);
       cout<<endl<<Tabs(3) <<"Do you wnat to play Again Y/NO ??";
       cin>>PlayAgain;
       } while (PlayAgain == 'Y' || PlayAgain=='y');
       
    }
int main()
{
     srand((unsigned)time(NULL));


     StartGame();
     
     return 0;

} 






