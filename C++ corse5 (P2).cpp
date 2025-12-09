#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enQuestionLevel { Easy = 1, Mid = 2, Hard = 3, MixLevel = 4 };
enum enOperationType { Add = 1, Subtract = 2, Multiplication = 3, Division = 4, MixOperations = 5 };

int ReadNumber(string Message)
{
	int num;
	cout << Message << endl;
	while (!(cin >> num) || num <= 0)
	{
		cout << "Invalid input. Please enter a positive whole number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	return num;
}

int RandomNumber(int from, int to) 
{
	return rand() % (to - from + 1) + from;
}

int GetNumberByLevel(enQuestionLevel level)
{
	switch (level)
	{
	case Easy: return RandomNumber(1, 10);
	case Mid: return RandomNumber(10, 50);
	case Hard: return RandomNumber(50, 100);
	case MixLevel: return RandomNumber(1, 100);
	default: return RandomNumber(1, 10);
	}
}

enQuestionLevel ReadQuestionLevel()
{
	int input;
	do {
		cout << "Enter Question Level [1] Easy, [2] Mid, [3] Hard, [4] Mix: ";
		while (!(cin >> input)) {
			cout << "Invalid input. Please enter a number between 1 and 4: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	} while (input < 1 || input > 4);
	return (enQuestionLevel)input;
}

enOperationType RandomOperator()
{
	return (enOperationType)RandomNumber(1, 4);
}

enOperationType ReadOperation()
{
	int input;
	do {
		cout << "Enter Operation Type [1] Add, [2] Subtract, [3] Multiplication, [4] Division, [5] Mix: ";
		while (!(cin >> input)) {
			cout << "Invalid input. Please enter a number between 1 and 5: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	} while (input < 1 || input > 5);

	return (enOperationType)input;
}

void MathGame(int QuestionsNumber)
{
	enQuestionLevel level = ReadQuestionLevel(); 
	enOperationType Operation = ReadOperation();        

	for (int i = 0; i < QuestionsNumber; ++i) 
	{
		enOperationType currentOperation = (Operation == MixOperations)? RandomOperator(): Operation;
		int num1 = GetNumberByLevel(level);
		int num2 = GetNumberByLevel(level);
		int correctAnswer, userAnswer;

		cout << "\nQuestion [" << i + 1 << "]\n";

		switch (currentOperation)
		{
		case Add:
			cout << num1 << " + " << num2 << " = ";
			correctAnswer = num1 + num2;
			break;

		case Subtract:
			cout << num1 << " - " << num2 << " = ";
			correctAnswer = num1 - num2;
			break;

		case Multiplication:
			cout << num1 << " * " << num2 << " = ";
			correctAnswer = num1 * num2;
			break;

		case Division:
			while (num2 == 0 || num1 % num2 != 0) num2 = GetNumberByLevel(level);
			cout << num1 << " / " << num2 << " = ";
			correctAnswer = num1 / num2;
			break;

			default:
			continue;
		}

		cin >> userAnswer;

		if (userAnswer == correctAnswer)
		{
			cout << "Correct!\n";
			system("color 2f");
		}
		
		else 
		{
		cout << "\aWrong! The correct answer is " << correctAnswer << endl;
		system("color 4f");
		}
			
	}
}

int main() 
{
	srand((unsigned)time(0));  
	int num = ReadNumber("How many questions do you want to solve?");
	MathGame(num);
	return 0;
}


