// Submarine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;


int checkTarget(int, int);//prototypes/declarations or as Cliff calls them signatures
int checkSubBearing(int);//the title matters not, what does matter is that our functions are declared prior to any use of them in c++
int checkClosestTarget(int, int[]); 
int main() {
	int sub = 0;//set intial heading to 0
	int targets[4];//array of enemies
	cout << 
		"                               o o\n" 
		"                               o ooo\n" 
		"                                 o oo\n" 
		"                                    o o      |   #)\n" 
		"                                     oo     _|_|_#_\n" 
		"                                       o   | U505  |\n" 
		"  __                    ___________________|       |_________________\n" 
		" |   -_______-----------                                              \\\n"  //I'll need to remember for future reference a backslash ENDS a string 
		">|    _____                                                   ---      )\n"  // so you need use more if you need visible backslashes like I'm doing for this ascii art
		" |__ -     ---------_________________________________________________ /\n";
	//how do you prefer your sub? nauti....ca
	cout << "hostile targets detected at bearings (input four targets using values between 1-360) " << endl;
	cout << "Priority Target " << 1 << " detected at:";
	cin >> targets[0];//inserts priority targets bearing
	for (int i = 1; i < 4; i++)
	{
		cout << "Target " << (i + 1) << " detected at:";//arrays start at 0 so we increment the output for out visual pleasure

		cin >> targets[i];
	}
	sub -= checkTarget(sub, targets[0]); //change submarine's heading to face the bearing of the enemy target
	sub = checkSubBearing(sub);//set submarine's new heading as a valid value
	cout << "sub is pointed at bearing: " << sub << endl;
	cout << "torpedoes away" << endl;
	cout << "Priority Target at bearing "<< sub << " destroyed" << endl;//yummy flavor text
	targets[0] = -1;//target dead set it to -1 to assign it as dead for the array
	bool liveTargets = true;
	while (liveTargets)
	{
		int target = checkClosestTarget(sub, targets);

		liveTargets = false;//if we get through all this logic with all the array's values set to -1 it will exit as false
		for (int i = 1; i < 4; i++)
		{
			if (target == targets[i])
			{
				sub -= checkTarget(sub, targets[i]);//turn submarine to face target
				sub = checkSubBearing(sub);
				cout << "torpedoes away" << endl;
				cout << "target at bearing " << sub << " destroyed" << endl;
				targets[i] = -1; //target destroyed
			}
				
			if (targets[i] > -1)//setting it back to true so we don't end the while loop if any target remains active
				liveTargets = true;
		}
	}
}
int checkTarget(int subBearing, int targetBearing)//good for one target
{
	int diff = fmod(subBearing - targetBearing, 360);
	if (diff > 180)//if difference is more that 180 away in this direction
	{
		diff -= 360; //turn the other way
	}
	else if (diff < -180)//if difference is more that 180 away in this direction
	{
		diff += 360; //turn the other way
	}

	if (diff > 0)
		cout << "turning left by " << diff << " degrees" << endl;
	else if (diff < 0)
		cout << "turning right by " << -diff << " degrees" << endl;
	else if (diff == 0)
		cout << "holding this heading for secondary target" << endl;
	return diff;
}

int checkSubBearing(int subBearing)//turning the sub via differences can easily enter negative values or go over 360, this corrects that
{
	
	int check = subBearing;
	if (check < 0)
	{
		check = check + 360;
	}
	if (check > 360)
	{
		check = check - 360;
	}
	return check;
}

int checkClosestTarget(int subBearing, int targets[])
{
	int closestEnemy=361;//initialising with a high value so we can compare and replace it with a lower one
	
	for (int i = 0; i < 4; i++) {
		if (targets[i] > -1)//targets with a value of -1 are destroyed so we don't check them
		{
			int diff = fmod(subBearing - targets[i], 360);
			if (diff > 180)
			{
				diff -= 360;
			}
			else if (diff < -180)
			{
				diff += 360;
			}
			
			if (abs(diff) < abs(closestEnemy))//smallest absolute value, good for checking closest difference(positive or negative)
			{
				closestEnemy = diff;
			}
		}
	}
	//the point of this function was to give us the location of the closest enemy, we need to find smallesst difference but we need to return the location of the target
	closestEnemy = subBearing - closestEnemy; //now that we have the smallest difference we have to return it back to a bearing to change the heading for our sub
	closestEnemy = checkSubBearing(closestEnemy); //also need to correct our heading if we go outside of the 0-359 range
	cout << "closest target is at bearing " << closestEnemy  << endl; //displaying data and flavor
	return closestEnemy;
}

  //                               o o
  //                               o ooo
  //                                 o oo
  //                                    o o      |   #)
  //                                     oo     _|_|_#_
  //                                       o   | U505  |
  //  __                    ___________________|       |_________________
  // |   -_______-----------                                              \
  //>|    _____                                                   ---      )
  // |__ -     ---------_________________________________________________ /
