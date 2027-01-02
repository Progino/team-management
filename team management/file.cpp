#include "options.h"
#include "file.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>

const string pla = "players.txt";

const string tra = "trainings.txt";

void savePlayer() {
	ofstream file(pla);
	if (!file.is_open()) {
		return;
	}
	for (int i = 0; i < player.size();i++) {
		file << player[i].name << ";" << player[i].surname << ";" << player[i].birth << ";" << endl;
		file << player[i].number << ";" << player[i].role << ";" << player[i].status << ";" << endl;
		file << player[i].technique << ";" << player[i].physical << ";" << player[i].tactical << ";" << player[i].attitude << ";" << endl;
		file << player[i].presence << ";" << endl;
	}
	file.close();
}

void loadPlayer() {
	ifstream file(pla);
	if (!file.is_open()) {
		return;
	}
	string line;
	while (getline(file, line) && !line.empty()) {
		PLAYER p;
		stringstream ss(line);
		string name;
		string surname;
		string birth;
		getline(ss, name, ';');
		getline(ss, surname, ';');
		getline(ss, birth, ';');
		p.name = name;
		p.surname = surname;
		p.birth = birth;
		if (getline(file, line)) {
			stringstream ss(line);
			string number;
			string role;
			string status;
			getline(ss, number, ';');
			getline(ss, role, ';');
			getline(ss, status, ';');
			p.number = stoi(number);
			p.role = role;
			p.status = status;
		}
		if (getline(file, line)) {
			stringstream ss(line);
			string technique;
			string physical;
			string tactical;
			string attitude;
			getline(ss, technique, ';');
			getline(ss, physical, ';');
			getline(ss, tactical, ';');
			getline(ss, attitude, ';');
			p.technique = stoi(technique);
			p.physical = stoi(physical);
			p.tactical = stoi(tactical);
			p.attitude = stoi(attitude);
		}
		if (getline(file, line)) {
			stringstream ss(line);
			string presence;
			getline(ss, presence, ';');
			p.presence = stoi(presence);
		}
		player.push_back(p);
	}
	file.close();
}

void saveTraining() {
	ofstream file(tra);
	if (!file.is_open()) {
		return;
	}
	
	for (int i = 0;i < training.size();i++) {
		file << training[i].day << ";" << training[i].month << ";" << training[i].focus << ";" << endl;
		for (int j = 0; j < training[i].workout.size(); j++) {
			file << training[i].workout[j].name << ";" << training[i].workout[j].times << ";";
		}
		file << endl;
	}
	file.close();
}

void loadTraining() {
	ifstream file(tra);
	if (!file.is_open()) {
		return;
	}
	
	string line;
	while (getline(file, line) && !line.empty()) {
		TRAINING t;
		stringstream ss(line);
		string day;
		string month;
		string focus;
		getline(ss, day, ';');
		getline(ss, month, ';');
		getline(ss, focus, ';');
		t.day = stoi(day);
		t.month = stoi(month);
		t.focus = focus;
		if (getline(file, line)) {
			stringstream ss(line);
			string name;
			while (getline(ss, name, ';')) {
				string times;
				getline(ss, times, ';');
				WORKOUT w;
				w.name = name;
				w.times = stoi(times);
				t.workout.push_back(w);
			}
		}
		training.push_back(t);
	}
	file.close();
}