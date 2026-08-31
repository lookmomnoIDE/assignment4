/* ---------------------------------------------------------------------------
** I attest that this following code represents my own work and is subject to
** the plagiarism policy found in the course syllabus.
** 
** Class: 			CSC 242
** Assignment: 		Assignment 4
** File: 			main.cpp
** Description: 	Quantity Counter
**
** Author: 			Cameron Beckwith
** Date: 			08/24/2026
** -------------------------------------------------------------------------*/


#include <iostream>
#include <string>
#include <sstream>
#include <array>
#include <chrono>
#include <vector>


std::string title = R"raw(
 ______     ______     __  __     __   __     ______   ______     ______    
/\  ___\   /\  __ \   /\ \/\ \   /\ "-.\ \   /\__  _\ /\  ___\   /\  == \   
\ \ \____  \ \ \/\ \  \ \ \_\ \  \ \ \-.  \  \/_/\ \/ \ \  __\   \ \  __<   
 \ \_____\  \ \_____\  \ \_____\  \ \_\\"\_\    \ \_\  \ \_____\  \ \_\ \_\ 
  \/_____/   \/_____/   \/_____/   \/_/ \/_/     \/_/   \/_____/   \/_/ /_/ 
)raw";


//Forward declarations
bool isDigits(const std::string &str);
std::vector<bool> coinFlips(unsigned int numFlips);
bool bounded_rand(unsigned range);
unsigned int count(std::vector<bool> flips);





int main()
{
	// 1. Get the current time point
    auto now = std::chrono::system_clock::now();
    
    // 2. Compute the duration since the epoch (1970-01-01)
    auto duration = now.time_since_epoch();
    
    // 3. Cast the duration specifically to seconds
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(duration);
	//running bool
	bool running = true;
	//seeding rand() with system time in seconds. Not good for security, fine for low stakes programming.
	srand(seconds.count());
	//main loop
	while(running)
	{
		//setting up variables
		std::string input;
		unsigned int N = 0;
		std::cout << title << std::endl;
		std::cout << "Enter a positive number(BECAUSE WE'RE POSITIVE HERE) or --help, -h, or ? for help." << std::endl;
		std::getline(std::cin, input);
		std::istringstream iss(input);
		iss >> input >> N;
		if(input == "--help" || input == "-h" || input == "?")
		{
			std::cout << "--help, -h, or ? for the help menu" << std::endl;
			std::cout << "--quit or -q to quit the program" << std::endl;
			std::cout << "-a [number of coin flips]" << std::endl;
		}
		else if(input == "--quit" || input == "-q")
		{
			std::cout << "Goodbye!:)" << std::endl;
			running = false;
		}
		//checking to make sure its only digits
		/*
		else if(isDigits(input) == false)
		{
			std::cout << "Careful, there bucko, don't want to upset the terminal!" << std::endl;
			std::cout << "Numbers only please... and they had better be positive." << std::endl;
		}
		*/
		//no empty inputs allowed!
		else if(input.empty())
		{
			std::cout << "not gonna get me there! maybe sommewhere else though!" << std::endl;
		}
		//Todo: handle for longer inputs
		else if (input.length() > 9)
		{
			std::cout << "Nope, not here either." << std::endl;
		}
		//Magic
		else if(input == "-a")
		{
			unsigned int heads = count(coinFlips(N));
			std::cout << "Heads: " << heads << " Tails: " << N - heads << std::endl;
			if(heads > N - heads)
			{
				std::cout << "There were more heads!" << std::endl;
			}
			else
			{
				std::cout << "There were more Tails!" << std::endl;
			}
		}
		
	}
}


bool isDigits(const std::string &str)
{
	//declare digits
	std::string digits = "0123456789";
	bool justDigits = true;
	//this might be wrongish, but just keep track of the matching characters and if the length of the string == the counter, then they must all be digits. 
	unsigned int counter = 0;
	//incrementing through the string
	for(int i = 0; i < str.length(); i++)
	{
		//incrementing the digits
		for(int j = 0; j < digits.length(); j++)
		{
			//checking if the digit matches the one in the string.
			if(digits[j] == str[i])
			{
				//if it does increment the counter. 
				counter++;
			}
		}
	}
	//if the counter doesnt match the length of the string, then it must have some erroneous character. 
	if(counter != str.length())
	{
		justDigits = false;
	}
	return justDigits;
}


std::vector<bool> coinFlips(unsigned int numFlips)
{
	std::vector<bool> flips;
	flips.reserve(numFlips);
	for(unsigned int i = 0; i < numFlips; i++)
	{
		flips.push_back(bounded_rand(1));
	}
	return flips;
}


bool bounded_rand(unsigned range)
{  
	unsigned int x = rand();
    if(x % 2 == 0)
    {
    	//even
    	return true;
    }
    else if(x % 2 != 0)
    {
    	//odd
    	return false;
    }
}


unsigned int count(std::vector<bool> flips)
{
	unsigned int headsCounter = 0;
	unsigned int length = flips.size();
	for(unsigned int i = 0; i < length; i++)
	{
		if(flips[i] == true)
		{
			headsCounter++;
		}
	}
	return headsCounter;
}