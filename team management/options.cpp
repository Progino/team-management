#include "system.h"
#include "options.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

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
			cout << "-------------------------------------------------------------" << endl;
			cout << "                          ROSTER                             " << endl;
			cout << "-------------------------------------------------------------" << endl << endl;
			cout << left << setw(5) << "#";
			cout << setw(22) << "PLAYER";
			cout << setw(14) << "ROLE";
			cout << setw(13) << "BIRTH";
			cout << setw(12) << "STATUS"<<endl;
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
					clear();
					break;
				}
				case 2: {
					system("cls");
					cout << "Insert the new surname" << endl;
					cout << "Previously: " << player[c].surname;
					getline(cin, player[c].surname);
					cout << endl << "Surname updated";
					clear();
					break;
				}
				case 3: {
					system("cls");
					cout << "Insert the new date of birhtday(xx/xx/xxxx)" << endl;
					cout << "Previuosly: " << player[c].birth;
					getline(cin, player[c].birth);
					cout << endl << "date of birth updated";
					clear();
					break;
				}
				case 4: {
					system("cls");
					cout << "Insert the new jersey number" << endl;
					cout << "Previously: " << to_string(player[c].number) << endl;
					player[c].number = inputControl(1, 99);
					cout << endl << "Jersey number updated";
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
			//skill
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

/*void training() {

}

void matches() {

}

void analytics() {

}

void share() {

}

void settings() {

}*/