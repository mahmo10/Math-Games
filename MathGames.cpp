#include<iostream>
#include<cstdlib>
using namespace std;

enum enDeterminethelevel { Easy = 1, Med = 2, Hard = 3, Mix = 4 };
enum enDefinetheprocess { Add = 1, Sub = 2, Mul = 3, Div = 4, mix = 5 };

struct StRoundinfo
{
    unsigned short NumberOfRuond = 0;
    unsigned short Num1 = 0;
    unsigned short Num2 = 0;
    enDefinetheprocess OpertionType;
    unsigned short Result = 0;
    unsigned RightAnswer = 0;
};

struct StGameResult
{
    int  HowMuchRound = 0;
    enDeterminethelevel Level;
    enDefinetheprocess Process;
    unsigned short RightAns = 0;
    unsigned short WrongAns = 0;
};

int RandomNumber(int from, int to)
{
    int A = rand() % (to - from + 1) + from;
    return A;
}

int ReadRoundsCount()
{
    int A = 0;
    do
    {
        cout << "\nHow Many Questions Do You Want To Answer : ";
        cin >> A;
    } while (A <= 0);
    return A;
}

enDeterminethelevel ReadDifficultyLevel()
{
    short A = 0;
    do
    {
        cout << "\nEnter Qustion Level | 1 Easy , 2 Med , 3 Hard , 4 Mix : ";
        cin >> A;
    } while (A < 1 || A > 4);
    return (enDeterminethelevel)A;
}

enDefinetheprocess ReadOperationType()
{
    short A = 0;
    do
    {
        cout << "\nEnter Question Type | 1 Add , 2 Sub , 3 Mul , 4 Div , 5 mix : ";
        cin >> A;
    } while (A < 1 || A > 5);

    return (enDefinetheprocess)A;
}

short GenerateNumberByLevel(enDeterminethelevel Level)
{
    switch (Level)
    {
    case enDeterminethelevel::Easy:
        return RandomNumber(1, 10);
    case enDeterminethelevel::Med:
        return RandomNumber(11, 40);
    case enDeterminethelevel::Hard:
        return RandomNumber(41, 80);
    default:
        return 0;
    }

}

short GenerateRandomNumber(enDeterminethelevel Level)
{
    if (Level == enDeterminethelevel::Mix)
    {
        return GenerateNumberByLevel((enDeterminethelevel)RandomNumber(1, 3));
    }

    return GenerateNumberByLevel(Level);
}

enDefinetheprocess SelectOperationType(enDefinetheprocess Op)
{
    if (enDefinetheprocess::mix == Op)
    {
        return (enDefinetheprocess)RandomNumber(1, 4);
    }
    return Op;
}

short CalculateCorrectAnswer(StRoundinfo info)
{
    switch (info.OpertionType)
    {
    case enDefinetheprocess::Add:
        return info.Num1 + info.Num2;
    case enDefinetheprocess::Sub:
        return info.Num1 - info.Num2;
    case enDefinetheprocess::Mul:
        return info.Num1 * info.Num2;
    case enDefinetheprocess::Div:
        return info.Num1 / info.Num2;
    default:
        return 0;
    }
}

string DrawLine(short NumberSapce)
{
    string A = "";
    for (int i = 1; i <= NumberSapce; i++)
    {
        A += "-";
    }
    return A;
}

short PrintQuestionAndReadAnswer(StRoundinfo info, int HowManyRound)
{
    char arr[4] = { '+','-','*','/' };
    short A = 0;
    cout << "\n\nQuestion [" << info.NumberOfRuond << "/" << HowManyRound << "]";
    cout << "\n\n  " << info.Num1 << "\n  " << info.Num2 << " " << arr[info.OpertionType - 1] << endl;
    cout << DrawLine(15) << endl;
    cin >> A;
    return A;
}

void SetScreenColor(short A)
{
    switch (A)
    {
    case 1:
        system("color 2f");
        break;
    case 2:
        system("color 4f");
    }
}

void PrintAnswerFeedback(bool A, short info)
{
    if (A)
    {
        cout << " \nYes Right Answer -:)\n\n";
        SetScreenColor(1);
    }
    else
    {
        cout << "\n Worng Answer " << endl;
        cout << " The Answer is : " << info;
        SetScreenColor(2);
    }
}

void CheckAnswerCorrectness(StRoundinfo info)
{
    if (info.Result == info.RightAnswer)
    {
        PrintAnswerFeedback(true, info.RightAnswer);
    }
    else
    {
        PrintAnswerFeedback(false, info.RightAnswer);
    }
}

void ShowGameSummary(StGameResult Game)
{
    string arr2[5] = { "+","-","*","/ ","Mix" };
    string arr[4] = { "Easy" ,"Med ","Hard" ,"Mix" };
    cout << endl;
    cout << " Number Of Questions    : " << Game.HowMuchRound << endl;
    cout << " Question Level         : " << arr[Game.Level - 1] << endl;
    cout << " OpType                 : " << arr2[Game.Process - 1] << endl;
    cout << " Number Of Right Answer : " << Game.RightAns << endl;
    cout << " Number Of Wrong Answer : " << Game.WrongAns << endl;
    cout << DrawLine(40) << endl;
}

void PrintPassOrFail(StGameResult Game)
{
    if (Game.RightAns >= Game.WrongAns)
    {
        cout << endl << endl << endl << endl << DrawLine(40);
        cout << "\n\n\t\tIs Pass ";
        cout << endl << endl << DrawLine(40);
    }
    else
    {
        cout << endl << endl << endl << endl << DrawLine(40);
        cout << "\n\n\t\t Is Fail ";
        cout << endl << endl << DrawLine(40);
    }
}

StGameResult PlayGame(int HowManyRound)
{
    StRoundinfo Readinfo;
    enDeterminethelevel Read = ReadDifficultyLevel();
    enDefinetheprocess Type = ReadOperationType();
    unsigned short RightAns = 0, WrongAns = 0;

    for (int GameRound = 1; GameRound <= HowManyRound; GameRound++)
    {
        Readinfo.NumberOfRuond = GameRound;
        Readinfo.Num1 = GenerateRandomNumber(Read);
        Readinfo.Num2 = GenerateRandomNumber(Read);
        Readinfo.OpertionType = SelectOperationType(Type);
        Readinfo.RightAnswer = CalculateCorrectAnswer(Readinfo);
        Readinfo.Result = PrintQuestionAndReadAnswer(Readinfo, HowManyRound);

        if (Readinfo.Result == Readinfo.RightAnswer)
        {
            RightAns++;
        }
        else
        {
            WrongAns++;
        }

        CheckAnswerCorrectness(Readinfo);
    }

    return { HowManyRound, Read, Type, RightAns, WrongAns };
}

void ResetScreen()
{
    system("cls");
    system("color 0f");
    cout << "\a";
}

void StartGame()
{
    char Playgame = 'Y';
    do
    {
        ResetScreen();
        StGameResult GameResult = PlayGame(ReadRoundsCount());
        PrintPassOrFail(GameResult);
        ShowGameSummary(GameResult);

        cout << "Do You Want To Play Again  | Y/N : ";
        cin >> Playgame;

    } while (Playgame == 'Y' || Playgame == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();

    cout << "MMMM";
    return 0;
}