#include "system.h"
#include "options.h"
#include "file.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

vector <PLAYER> player;

void roster() {
	system("cls");
	vector <string> a = { "View full roster","Add player","Update player info","Skill evaluation","Remove player","Exit"};
	while (true) {
		int b = menu(a, "ROSTER");
		switch (b) {
		case 1: {
			if (player.empty()) {
				cout << "--------------" << endl;
				cout << "    ROSTER    " << endl;
				cout << "--------------" << endl << endl;
				cout << "No player to view" << endl;
				cout << "Add a player first";
				clear();
				break;
			}
			vector <string> p = { "View Full roster","View skills","Exit"};
			int u = menu(p, "ROSTER");
			if (u == 3) {
				system("cls");
				break;
			}
			else if (u == 1) {
				cout << "-------------------------------------------------------------" << endl;
				cout << "                          ROSTER                             " << endl;
				cout << "-------------------------------------------------------------" << endl << endl;
				cout << left << setw(5) << "#";
				cout << setw(22) << "PLAYER";
				cout << setw(14) << "ROLE";
				cout << setw(13) << "BIRTH";
				cout << setw(12) << "STATUS" << endl;
				cout << "-------------------------------------------------------------" << endl;
				for (int i = 0;i < player.size();i++) {
					if (player[i].status != "active") {
						cout << "\033[31m";
					}
					cout << left << setw(5) << player[i].number;
					cout << setw(22) << (player[i].name + " " + player[i].surname);
					cout << setw(14) << player[i].role;
					cout << setw(13) << player[i].birth;
					cout << setw(12) << player[i].status << "\033[0m" << endl;
				}
				clear();
				break;
			}
			else if (u == 2) {
				cout << "-------------------------------------------------------------------------------" << endl;
				cout << "                                   SKILLS                                      " << endl;
				cout << "-------------------------------------------------------------------------------" << endl << endl;
				cout << left << setw(22) << "PLAYER" << setw(13) << "TECHNIQUE" << setw(12) << "PHYSICAL" << setw(12) << "TACTICAL" << setw(12) << "ATTITUDE" << setw(4) << "OVERALL" << endl;
				cout << "-------------------------------------------------------------------------------" << endl;
				for (int i = 0; i < player.size();i++) {
					if(player[i].technique == 0){
						cout << left << setw(22) << player[i].name + " " + player[i].surname;
						cout << setw(13) << "-" << setw(12) << "-";
						cout << setw(12) << "-" << setw(12) << "-" << setw(4) << "N/A" << endl;
					}
					else {
						float ov = (player[i].technique + player[i].physical + player[i].tactical + player[i].attitude) / 4.0f;
						cout << left << setw(22) << player[i].name + " " + player[i].surname;
						cout << setw(13) << player[i].technique << setw(12) << player[i].physical;
						cout << setw(12) << player[i].tactical << setw(12) << player[i].attitude << setw(4) << fixed << setprecision(1) << ov << endl;
					}
				}
				clear();
				break;
			}
		}
		case 2: {
			system("cls");
			cout << "----------------" << endl;
			cout << "   NEW PLAYER   " << endl;
			cout << "----------------" << endl << endl;
			PLAYER p;
			cout << "Insert the name: ";
			getline(cin, p.name);
			cout << endl << "Insert the surname: ";
			getline(cin, p.surname);
			cout <<endl << "Insert the date of birth(xx/xx/xxxx): ";
			getline(cin, p.birth);
			cout << endl <<  "Insert the jersey number: ";
			p.number = inputControl(1, 99);
			system("cls");
			vector <string> c = { "GK","DEF","MID","FWD" };
			int d = menu(c, "ROLE");
			switch (d) {
			case 1: {
				p.role = "goalkeeper";
				break;
			}
			case 2: {
				p.role = "defender";
				break;
			}
			case 3: {
				p.role = "midfielder";
				break;
			}
			case 4: {
				p.role = "forward";
				break;
			}
			}
			system("cls");
			cout << "----------------" << endl;
			cout << "   NEW PLAYER   " << endl;
			cout << "----------------" << endl << endl;
			cout << "Name         : " << p.name << " " << p.surname<<endl;
			cout << "number       : " << p.number << endl;  
			cout << "role         : " << p.role << endl;
			cout << "date of birth: " << p.birth << endl;
			player.push_back(p);
			savePlayer();
			clear();
			break;
		}
		case 3: {
			system("cls");
			if (player.empty()) {
				cout << "-----------------" << endl;
				cout << "  UPDATE PLAYER  " << endl;
				cout << "-----------------" << endl << endl;
				cout << "No player to update" << endl;
				cout << "Add a player first";
				clear();
				break;
			}
			vector <string> name;
			for (int i = 0;i < player.size();i++) {
				string n = player[i].name + " " + player[i].surname;
				name.push_back(n);
			}
			name.push_back("Exit");
			int c = menu(name, "UPDATE PLAYER") - 1;
			if (c == player.size()) {
				system("cls");
				break;
			}
			else {
				system("cls");
				vector <string> up = { player[c].name,player[c].surname,player[c].birth,"number " + to_string(player[c].number),player[c].role,player[c].status, "Exit"};
				int d = menu(up, "UPDATE");
				switch (d) {
				case 1: {
					system("cls");
					cout << "Insert the new name" << endl;
					cout << "Previously: " << player[c].name;
					getline(cin , player[c].name);
					cout << endl<< "Name updated";
					savePlayer();
					clear();
					break;
				}
				case 2: {
					system("cls");
					cout << "Insert the new surname" << endl;
					cout << "Previously: " << player[c].surname;
					getline(cin, player[c].surname);
					cout << endl << "Surname updated";
					savePlayer();
					clear();
					break;
				}
				case 3: {
					system("cls");
					cout << "Insert the new date of birhtday(xx/xx/xxxx)" << endl;
					cout << "Previuosly: " << player[c].birth;
					getline(cin, player[c].birth);
					cout << endl << "date of birth updated";
					savePlayer();
					clear();
					break;
				}
				case 4: {
					system("cls");
					cout << "Insert the new jersey number" << endl;
					cout << "Previously: " << to_string(player[c].number) << endl;
					player[c].number = inputControl(1, 99);
					cout << endl << "Jersey number updated";
					savePlayer();
					clear();
					break;
				}
				case 5: {
					system("cls");
					vector <string> f = { "GK","DEF","MID","FWD" };
					int e = menuS(f, "Select the new role\nPreviously: " + player[c].role + "\n");
					switch (e) {
					case 1: {
						player[c].role = "goalkeeper";
						cout <<endl << "Role updated";
						clear();
						break;
					}
					case 2: {
						player[c].role = "defender";
						cout << endl <<"Role updated";
						clear();
						break;
					}
					case 3: {
						player[c].role = "midfielder";
						cout <<endl << "Role updated";
						clear();
						break;
					}
					case 4: {
						player[c].role = "forward";
						cout << endl <<"Role updated";
						clear();
						break;
					}
					}
					savePlayer();
					break;
				}
				case 6: {
					system("cls");
					vector <string> f = { "active","suspended","injured" };
					int e = menuS(f, "Select new status\nPreviously: " + player[c].status + "\n");
					switch(e) {
					case 1: {
						player[c].status = "active";
						cout << endl << "Status updated";
						clear();
						break;
					}
					case 2: {
						player[c].status = "suspended";
						cout << endl << "Status updated";
						clear();
						break;
					}
					case 3: {
						player[c].status = "injured";
						cout << endl << "Status updated";
						clear();
						break;
					}
					}
					savePlayer();
					break;
				}
				case 7: {
					system("cls");
					break;
				}
				}
			}
			break;
		}
		case 4: {
			if (player.empty()) {
				cout << "----------------------" << endl;
				cout << "   SKILL EVALUATION   " << endl;
				cout << "----------------------" << endl << endl;
				cout << "No player to evaluate" << endl;
				cout << "Add a player first";
				clear();
				break;
			}
			vector <string> name;
			for (int i = 0;i < player.size();i++) {
				string s = player[i].name + " " + player[i].surname;
				name.push_back(s);
			}
			name.push_back("Exit");
			int d = menu(name, "SKILL EVALUATION") - 1;
			if (d == player.size()) {
				system("cls");
				break;
			}
			if (player[d].technique == 0) {
				system("cls");
				cout << "---------------------" << endl;
				cout << "  SKILL EVALUATION   " << endl;
				cout << "---------------------" << endl << endl;
				cout << name[d] << endl << endl;
				cout << "Insert a vote 1-10 for all skills" << endl << endl;
				cout << "Technique: ";
				player[d].technique = inputControl(1, 10);
				cout << endl << "Phisycal: ";
				player[d].physical = inputControl(1, 10);
				cout << endl << "Tactical: ";
				player[d].tactical = inputControl(1, 10);
				cout << endl << "Attitude: ";
				player[d].attitude = inputControl(1, 10);
				cout << endl << "Skill evaluation saved";
				savePlayer();
				clear();
				break;
			}
			else {
				system("cls");
				vector <string> skill = { "Technique " + to_string(player[d].technique),"Phisycal " + to_string(player[d].physical),"Tactical " + to_string(player[d].tactical),"Attitude " + to_string(player[d].attitude),"Exit"};
				int f = menu(skill, "SKILL EVALUATION");
				switch (f) {
				case 1: {
					cout << endl << "Insert the new technique vote: ";
					player[d].technique = inputControl(1, 10);
					cout << endl;
					clear();
					break;
				}
				case 2: {
					cout << endl << "Insert the new phisycal vote: ";
					player[d].physical = inputControl(1, 10);
					cout << endl;
					clear();
					break;
				}
				case 3: {
					cout << endl << "Insert the new tactical vote: ";
					player[d].tactical = inputControl(1, 10);
					cout << endl;
					clear();
					break;
				}
				case 4: {
					cout << endl << "Insert the new attitude vote: " << endl;
					player[d].attitude = inputControl(1, 10);
					clear();
					break;
				}
				case 5: {
					system("cls");
					break;
				}
				}
				savePlayer();
			}
			break;
		}
		case 5: {
			system("cls");
			if (player.empty()) {
				cout << "-----------------" << endl;
				cout << "  REMOVE PLAYER  " << endl;
				cout << "-----------------" << endl << endl;
				cout << " No player to remove" << endl;
				cout << " Add a player first";
				clear();
				break;
			}
			vector <string> name;
			for (int i = 0;i < player.size();i++) {
				string n = player[i].name + " " + player[i].surname;
				name.push_back(n);
			}
			name.push_back("Exit");
			int d = menu(name, "REMOVE PLAYER") - 1;
			if (d == player.size()) {
				system("cls");
				break;
			}
			else {
				vector <string> y = { "Yes","No" };
				int e = menuS(y, "\nAre you sure you want to delete " + player[d].name + " " + player[d].surname + "?");
				if (e == 1) {
					player.erase(player.begin() + (d));
					cout << endl << "Player removed succesfully";
					savePlayer();
					clear();
					break;
				}
				else if (e == 2) {
					cout << endl << "Player not removed";
					clear();
					break;
				}
			}


			break;
		}
		case 6: {
			system("cls");
			return;
		}
		}
	}
}

vector <TRAINING> training;

void train() {
	system("cls");
	if (player.empty()) {
		cout << "------------------------" << endl;
		cout << "  NEW TRAINING SESSION  " << endl;
		cout << "------------------------" << endl << endl;
		cout << "No player to train" << endl;
		cout << "Add a player first" << endl;
		clear();
		return;
	}
	while (true) {
		vector <string> s = { "New training session","Attendance leaderboard","Training history","Exit" };
		int a = menu(s, "TRAINING AND ATTENDANCE");
		switch (a) {
		case 1: {
			system("cls");
			cout << "------------------------" << endl;
			cout << "  NEW TRAINING SESSION  " << endl;
			cout << "------------------------" << endl << endl;
			TRAINING t;
			cout << "Insert the month(in number): ";
			t.month = inputControl(1, 12);
			cout << "Insert the day: ";
			if (t.month == 2) {
				t.day = inputControl(1, 28);
			}
			else if (t.month == 4 || t.month == 6 || t.month == 9 || t.month == 11) {
				t.day = inputControl(1, 30);
			}
			else if (t.month == 1 || t.month == 3 || t.month == 5 || t.month == 7 || t.month == 8 || t.month == 10 || t.month == 12) {
				t.day = inputControl(1, 31);
			}
			system("cls");
			vector <string> focus = { "Athletic","Tactical","Technical","Scrimmage" };
			int b = menu(focus, "FOCUS");
			switch (b) {
			case 1: {
				t.focus = "athletic";
				break;
			}
			case 2: {
				t.focus = "tactical";
				break;
			}
			case 3: {
				t.focus = "technical";
				break;
			}
			case 4: {
				t.focus = "scrimmage";
				break;
			}
			}
			system("cls");
			cout << "---------------" << endl;
			cout << "    WORKOUTS   " << endl;
			cout << "---------------" << endl << endl;
			cout << "How many exercises did you set? ";
			int r = inputControl(1, 100);
			cout << endl;
			for (int i = 0;i < r;i++) {
				WORKOUT w;
				cout << "Insert the name of the " << i+1 << " exercise  ";
				getline(cin, w.name);
				cout << endl << "How many sets? ";
				w.times = inputControl(1, 20);
				cout << endl;
				t.workout.push_back(w);
			}
			system("cls");
			for (int i = 0; i < player.size();i++) {
				vector <string> w = { "Present","Absent","Justified","Injured" };
				int q = menuS(w, "------------\n  PRESENCE  \n------------\n\nPlayer: " + player[i].name + " " + player[i].surname + "\n");
				switch (q) {
				case 1: {
					player[i].presence += 1;
					if (player[i].status == "injured") {
						player[i].status = "active";
					}
					break;
				}
				case 4: {
					player[i].status = "injured";
					break;
				}
				}
			}
			system("cls");
			cout << "------------------------" << endl;
			cout << "  NEW TRAINING SESSION  " << endl;
			cout << "------------------------" << endl << endl;
			training.push_back(t);
			cout << endl << "Training session added succesfully" << endl;
			saveTraining();
			savePlayer();
			clear();
			break;
		}
		case 2: {
			system("cls");
			if (training.empty()) {
				cout << "----------------" << endl;
				cout << "   ATTENDANCE   " << endl;
				cout << "----------------" << endl << endl;
				cout << "No trainings yet" << endl;
				cout << "Add a training first" << endl;
				clear();
				break;
			}
			
			cout << "---------------------------------------------" << endl;
			cout << "                  ATTENDANCE                 " << endl;
			cout << "---------------------------------------------" << endl << endl;
			cout << left << setw(22) << "NAME" << setw(12) << "SESSIONS" << setw(14) << "ATTENDANCE" << endl;
			cout << "---------------------------------------------" << endl;
			for (int i = 0; i < player.size();i++) {
				float at = (player[i].presence * 100.0f) / training.size();
				cout << left << setw(22) << player[i].name + " " + player[i].surname;
				cout << setw(12) << to_string(player[i].presence) + "/" + to_string(training.size());
				if (at <= 60 && at > 50) {
					cout << "\033[33m";
				}
				else if (at <= 50) {
					cout << "\033[31m";
				}
				else if (at > 60) { 
					cout << "\033[32m";
				}
				cout << setw(3) << fixed << setprecision(1) << at << "%" << "\033[0m" << endl;
			}
			clear();
			break;
		}
		case 3: {
			system("cls");
			if (training.empty()) {
				cout << "--------------------" << endl;
				cout << "  TRAINING HISTORY  " << endl;
				cout << "--------------------" << endl << endl;
				cout << "No trainings yet" << endl;
				cout << "Add atraining first" << endl;
				clear();
				break;
			}
			vector <string> tra;
			for (int i = 0; i < training.size();i++) {
				string m;
				if (training[i].day < 10) {
					m = "0" + to_string(training[i].day);
				}
				else {
					m = to_string(training[i].day);
				}
				if (training[i].month < 10) {
					m = m + "/0" + to_string(training[i].month);
				}
				else {
					m = m + "/" + to_string(training[i].month);
				}
				m = m + " - " + training[i].focus;
				tra.push_back(m);	
			}
			tra.push_back("Exit");

			while (true) {
				int p = menu(tra, "TRAINING HISTORY") - 1;
				if (p == tra.size() - 1) {
					system("cls");
					break;
				}
				else {
					cout << "--------------------" << endl;
					cout << "   " << tra[p].substr(0, 5) << " TRAINING  " << endl;
					cout << "--------------------" << endl << endl;
					cout << left << setw(15) << "EXERCISE" << "SETS" << endl;
					cout << "--------------------" << endl;
					for (int i = 0; i < training[p].workout.size();i++) {
						cout << left << setw(15) << training[p].workout[i].name << training[p].workout[i].times << endl;
					}
					clear();
				}
			}
			break;
		}
		case 4: {
			system("cls");
			return;
		}
		}
	}
}

vector <MATCH> match;

void matches() {
	system("cls");
	vector <string> a = { "Schedule new match","Manage call-ups","Log match result","Match history","Exit" };
	while (true) {
		int b = menu(a, "MATCHES AND LINEUPS");
		switch (b) {
		case 1: {
			cout << "-------------" << endl;
			cout << "  NEW MATCH  " << endl;
			cout << "-------------" << endl << endl;
			MATCH m;
			cout << "Insert the month(in number): ";
			m.month = inputControl(1, 12);
			cout << "Insert the day: ";
			if (m.month == 2) {
				m.day = inputControl(1, 28);
			}
			else if (m.month == 4 || m.month == 6 || m.month == 9 || m.month == 11) {
				m.day = inputControl(1, 30);
			}
			else if (m.month == 1 || m.month == 3 || m.month == 5 || m.month == 7 || m.month == 8 || m.month == 10 || m.month == 12) {
				m.day = inputControl(1, 31);
			}
			cout << endl << "Insert the opponent ";
			getline(cin, m.opponent);
			system("cls");
			vector <string> c = { "Home","Away" };
			int d = menu(c, "LOCATION");
			if (d == 1) {
				m.location = "home";
			}
			else if (d == 2) {
				m.location = "away";
			}
			system("cls");
			vector <string> e = { "League","Cup","Friendly" };
			int f = menu(e, "TYPE");
			switch (f) {
			case 1: {
				m.type = "league";
				break;
			}
			case 2: {
				m.type = "cup";
				break;
			}
			case 3: {
				m.type = "friendly";
				break;
			}
			}
			system("cls");
			cout << "-------------" << endl;
			cout << "    RECAP    " << endl;
			cout << "-------------" << endl << endl;
			cout << "Date:     ";
			if (m.day < 10) {
				 cout << "0" + to_string(m.day);
			}
			else {
				cout << to_string(m.day);
			}
			if (m.month < 10) {
				cout << "/0" + to_string(m.month) << endl;;
			}
			else {
				cout << "/" + to_string(m.month) << endl;
			}
			cout << "Opponent: " << m.opponent << endl;
			cout << "Location: " << m.location << endl;
			cout << "Type:     " << m.type << endl;
			match.push_back(m);
			saveMatch();
			clear();
			break;
		}
		case 2: {

			break;
		}
		case 3: {

			break;
		}
		case 4: {

			break;
		}
		case 5: {
			system("cls");
			return;
		}
		}
	}
}

void analytics() {
	system("cls");
	cout << "-------------------------" << endl;
	cout << "  ANALYTICS AND REPORTS  " << endl;
	cout << "-------------------------" << endl << endl;
	cout << "COMING SOON" << endl;
	clear();
	return;
}

void share() {
	system("cls");
	cout << "----------------------" << endl;
	cout << "   EXPORT AND SHARE   " << endl;
	cout << "----------------------" << endl << endl;
	cout << "COMING SOON" << endl;
	clear();
	return;
}

void settings() {
	system("cls");
	cout << "--------------" << endl;
	cout << "   SETTINGS   " << endl;
	cout << "--------------" << endl << endl;
	cout << "COMING SOON" << endl;
	clear();
	return;
}