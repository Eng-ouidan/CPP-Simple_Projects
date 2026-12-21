#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enQuestionsLevel
{
    easy = 1,
    Med = 2,
    Hard = 3,
    Mix = 4
};

enum enOperationType
{
    Add = 1,
    Sub = 2,
    Mul = 3,
    Div = 4,
    MixOp = 5
};

string GetOpTypeSympol(enOperationType OpType)
{

    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mul:
        return "*";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix ";
    }
}

string GetQuestionLevelText(enQuestionsLevel QuestionsLevel)
{
    string arrQuestionLevelText[4] = {"Eeasy", "Med", "Hard", "Mix"};
    return arrQuestionLevelText[QuestionsLevel - 1];
}

int RandomNumber(int From, int To)
{

    return rand() % (To - From + 1) + From;
}

float ReadHowManyQuestions()
{

    float NumberOfQuestions = 0;
    do
    {
        cout << "How maney questions do you want to answer ?....>>" << endl;
        cin >> NumberOfQuestions;
    } while (NumberOfQuestions < 1 || NumberOfQuestions > 10);

    return NumberOfQuestions;
}

enQuestionsLevel ReadQustionLevel()
{

    float QustionLevel = 0;

    // cout<<"Enter Question Level [1] Easy,[2] Med, [3] Hard, [4] Mix?...."<<endl;
    do
    {
        cout << "Enter Question Level [1] Easy,[2] Med, [3] Hard, [4] Mix" << endl;
        cin >> QustionLevel;
    } while (QustionLevel < 1 || QustionLevel > 4);

    return (enQuestionsLevel)QustionLevel;
}

enOperationType ReadOpType()
{
    short OpType = 0;

    do
    {
        cout << "Enter Operation Type [1] Add, [2] sub, [3] Mul, [4] Div, [5] Mix ? " << endl;
        cin >> OpType;
    } while (OpType < 1 || OpType > 5);

    return (enOperationType)OpType;
}

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionsLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQUizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool IsPass = false;
};

int SimpleCalcutator(int Number1, int Number2, enOperationType OpType)
{

    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mul:
        return Number1 * Number2;
    case enOperationType::Div:
        return Number1 / Number2;
    default:
        return Number1 + Number2;
    }
}

enOperationType GetRandomOperationType()
{
    int Op = RandomNumber(1, 4);
    return (enOperationType)Op;
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionsLevel, enOperationType OpType)
{

    stQuestion Question;
    if (QuestionsLevel == enQuestionsLevel::Mix)
    {
        QuestionsLevel = (enQuestionsLevel)RandomNumber(1, 3);
    }
    // تخزين المستوى النهائي داخل Struct
    Question.QuestionsLevel = QuestionsLevel;

    if (OpType == enOperationType::MixOp)
    {
        OpType = GetRandomOperationType();
    }
    Question.OperationType = OpType; // Start Generating The Question

    switch (QuestionsLevel)
    {
    case enQuestionsLevel::easy:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);

        Question.CorrectAnswer = SimpleCalcutator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionsLevel = QuestionsLevel;
        return Question;
    case enQuestionsLevel::Med:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);

        Question.CorrectAnswer = SimpleCalcutator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionsLevel = QuestionsLevel;
        return Question;
    case enQuestionsLevel::Hard:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);

        Question.CorrectAnswer = SimpleCalcutator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionsLevel = QuestionsLevel;
        return Question;
    }

    return Question;
}

void GenerateQuizzQuestion(stQUizz &Quizz)
{
    for (short Question = 0; Question < Quizz.NumberOfQuestions; Question++)
    {
        Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }
}

int ReadQuestionAnswer()
{
    int Answer = 0;
    cin >> Answer;
    return Answer;
}

void PrintTheQuestion(stQUizz &Quizz, short QuestionNumber)
{

    cout << "\n";
    cout << "Question [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "] \n \n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quizz.QuestionList[QuestionNumber].Number2 << "";
    cout << GetOpTypeSympol(Quizz.QuestionList[QuestionNumber].OperationType);
    cout << "\n-------\n";
}

void setScreenColor(bool Right)
{

    if (Right)
    {
        system("Color 2F");
    }
    else
        system("Color 4F");
    cout << "\a";
}

void CorrectTheQuestionAnswer(stQUizz &Quizz, short QuestionNumber)
{

    if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        Quizz.NumberOfWrongAnswers++;
        cout << "wrong Answer :-(\n";
        cout << "The right Answer is:";
        cout << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
        cout << "\n";
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswers++;
        cout << "right Answer :-) \n ";
    }
    cout << endl;

    setScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}

void AskAndCorrectQuestionListAnswer(stQUizz &Quizz)
{

    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);
        Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();
        CorrectTheQuestionAnswer(Quizz, QuestionNumber);
    }

    Quizz.IsPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}

string GetFinalresultsText(bool Pass)
{

    if (Pass)
        return "Pass :-)";
    else
        return "Fail :-(";
}

void PrintQuizzResult(stQUizz &Quizz)
{
    cout << "\n";
    cout << "---------------------------------\n\n";
    cout << "Final result is " << GetFinalresultsText(Quizz.IsPass) << "\n\n";
    cout << "---------------------------------\n\n";

    cout << "Number Of Questions:" << Quizz.NumberOfQuestions << endl;
    cout << "Question Level :" << GetQuestionLevelText(Quizz.QuestionsLevel) << endl;
    cout << "OpType :" << GetOpTypeSympol(Quizz.OpType) << endl;
    cout << "Number of rghit answers :" << Quizz.NumberOfRightAnswers << endl;
    cout << "Number of wrong answers :" << Quizz.NumberOfWrongAnswers << endl;
    cout << "---------------------------------\n";
}

void PlayMathGame()
{
    stQUizz Quizz;
    Quizz.NumberOfQuestions = ReadHowManyQuestions();
    Quizz.QuestionsLevel = ReadQustionLevel();
    Quizz.OpType = ReadOpType();

    GenerateQuizzQuestion(Quizz);
    AskAndCorrectQuestionListAnswer(Quizz);
    PrintQuizzResult(Quizz);
    ;
}

void ResetScreen()
{

     system("cls");

     system("Color 0F");
}

void StartGame()
{

    char PlayAgain = 'Y';
    do
    {
         ResetScreen();
        PlayMathGame();

        cout << endl
             << "Do you want to play Again? Y/N? ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{

    srand((unsigned)time(NULL));

    StartGame();
    
    return 0;
}