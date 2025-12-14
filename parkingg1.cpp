#include <iostream>
#include<string>
#include<fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include<math.h>
#define MAXSIZE 200
int capacity = MAXSIZE;
int price30 = 10000;
int price60 = 15000;
int price1440 = 50000;
struct Car {
	std::string code;
	std::string time;
	std::string leavetime;
	std::string cost;
	int taradod = 1;
};
void menu();
void EnterCar();
void ExitCar();
void Status();
void SearchCar();
void CarList();
int Expense(int Totalminutes);
void Report();
void Setting();
void Time(const std::string& timeStr, int& y, int& m, int& d, int& h, int& min, int& s);
int TimeDifference(std::string time, std::string leavetime);
std::string getCurrentFormattedTime();
bool findCar(std::string code);
bool CheckCode(std::string code);
int ReadCar(Car Cars[]);
bool continu();
void Portaradod();
int main()
{
	menu();
}
bool CarinParking(std::string code)
{
	std::ifstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "File not found!\n";
		exit(-1);
	}
	Car car;
	int count = 0;
	while (std::getline(f >> std::ws, car.code, '\t')) {
		std::getline(f >> std::ws, car.time, '\t');
		std::getline(f >> std::ws, car.leavetime, '\t');
		std::getline(f >> std::ws, car.cost, '\n');
		if (car.code == code && car.leavetime == "-") {
			return false;
		}
	}
	return true;
	f.close();
}
bool continu() {
	int x;
	std::cout << "if back to menu (input 1)....if continue (input 2)\n";
	std::cout << "input x:";
	std::cin >> x;
	if (x == 1)
		return true;
	else if (x == 2)
		return false;
}
bool findCar(std::string code)
{
	std::ifstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "File not found!\n";
		exit(-1);
	}
	Car car;
	while (f >> car.code >> car.time >> car.leavetime >> car.cost) {
		if (car.code == code)
			return true;
	}
	return false;
}
bool CheckCode(std::string code)
{
	if (code.size() != 6)
		return false;
	if (!isdigit(code[0]) || !isdigit(code[1]))
		return false;
	if (!isalpha(code[2]))
		return false;
	for (int i = 3; i < 6; i++)
		if (!isdigit(code[i]))
			return false;
	return true;
}
int ReadCar(Car Cars[]) {
	std::ifstream f("D:\\Users\\AS\\Desktop\\log.txt", std::ios::in);
	if (!f)
	{
		std::cout << "file not found..\n";
		exit(-1);
	}
	int count = 0;
	while (count < MAXSIZE && std::getline(f >> std::ws, Cars[count].code, '\t')) {
		std::getline(f >> std::ws, Cars[count].time, '\t');
		std::getline(f >> std::ws, Cars[count].leavetime, '\t');
		std::getline(f >> std::ws, Cars[count].cost, '\n');
		count++;
	}
	f.close();
	return count;
}
void Time(const std::string& timeStr, int& y, int& m, int& d, int& h, int& min, int& s) {
	std::stringstream ss(timeStr);
	char dash1, dash2, space, colon1, colon2;
	ss >> y >> dash1 >> m >> dash2 >> d >> space >> h >> colon1 >> min >> colon2 >> s;
}
int TimeDifference(std::string time, std::string leavetime) {
	int y1, m1, d1, h1, min1, s1;
	int y2, m2, d2, h2, min2, s2;
	Time(time, y1, m1, d1, h1, min1, s1);
	Time(leavetime, y2, m2, d2, h2, min2, s2);
	int t1 = (m1 * 30 + d1) * 24 * 60 + h1 * 60 + min1;
	int t2 = (m2 * 30 + d2) * 24 * 60 + h2 * 60 + min2;
	int Totalminutes = t2 - t1;
	return Totalminutes;
}
std::string getCurrentFormattedTime() {
	std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
	time_t now_c = std::chrono::system_clock::to_time_t(now);
	tm localTime;
	errno_t err = localtime_s(&localTime, &now_c);
	if (err != 0) {
		return "Error: Time conversion failed with localtime_s.";
	}
	std::stringstream ss;
	ss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
	return ss.str();
}
void menu()
{
	int k;
	while (true) {
		system("cls");
		std::cout << "1 Enter Car" << std::endl;
		std::cout << "2 Exit Car " << std::endl;
		std::cout << "3 Status " << std::endl;
		std::cout << "4 Search car " << std::endl;
		std::cout << "5 CarList " << std::endl;
		std::cout << "6 Report " << std::endl;
		std::cout << "7 Setting " << std::endl;
		std::cout << "8 Exit " << std::endl;
		do {
			std::cout << "Input number:";
			std::cin >> k;
		} while (k < 0 || k>8);
		system("cls");
		if (k == 1)
			EnterCar();
		if (k == 2)
			ExitCar();
		if (k == 3)
			Status();
		if (k == 4)
			SearchCar();
		if (k == 5)
			CarList();
		if (k == 6)
			Report();
		if (k == 7)
			Setting();
		if (k == 8)
		{
			std::cout << "End of program...!\n";
			break;
		}
	}
}
void EnterCar() {
	std::ofstream f("D:\\Users\\AS\\Desktop\\log.txt", std::ios::app);
	if (!f) {
		std::cout << "file not found...\n";
		exit(-1);
	}
	if (capacity > MAXSIZE)
		std::cout << "parking is full...";
	Car code;
	while (true) {
		std::cout << "Enter code:";
		std::cin >> code.code;
		if (!CheckCode(code.code)) {
			std::cout << "pelak not true\n";
			if (continu())
				return;

		}
		else if (!CarinParking(code.code)) {
			std::cout << "pelak in parking\n";
			if (continu())
				return;
		}
		else
			break;
	}
	std::string time = getCurrentFormattedTime();
	f << code.code << '\t' << time << '\t' << "-" << "\t0" << '\n';
	f.close();
	std::cout << "Car information saved successfully.\n";
	system("pause");
}
void ExitCar() {
	Car cars[MAXSIZE];
	int TotalCars = ReadCar(cars);
	std::string inputcode;
	while (true)
	{
		std::cout << "Enter code:";
		std::cin >> inputcode;
		if (CheckCode(inputcode) && !CarinParking(inputcode))
			break;
		else
			std::cout << "Pelak not founf...Enter the Code again...\n";
	}
	int index = -1;
	for (int i = TotalCars - 1; i >= 0; i--) {
		if (cars[i].code == inputcode && cars[i].leavetime == "-") {
			index = i;
			break;
		}
	}
	if (index == -1) {
		std::cout << "Car not found or already exited!\n";
		system("pause");
		return;
	}
	std::string leavetime = getCurrentFormattedTime();
	cars[index].leavetime = leavetime;
	int minutes = TimeDifference(cars[index].time, leavetime);
	int cost = Expense(minutes);
	cars[index].cost = std::to_string(cost);
	std::ofstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "file not found...\n";
		system("pause");
		exit(-1);
	}
	for (int i = 0; i < TotalCars; i++) {
		f << cars[i].code << '\t' << cars[i].time << '\t' << cars[i].leavetime << '\t' << cars[i].cost << '\n';
	}
	f.close();

	std::cout << "Exit saved...! Cost:" << cost << "Toman\n";
	system("pause");
	system("cls");
}
void Status() {
	std::fstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "Not found file...\n";
		exit(-1);
	}
	Car temp;
	int cars = 0;
	std::string line;
	while (std::getline(f >> std::ws, temp.code, '\t')) {
		std::getline(f >> std::ws, temp.time, '\t');
		std::getline(f >> std::ws, temp.leavetime, '\t');
		std::getline(f >> std::ws, temp.cost, '\n');
		if (std::stoi(temp.cost) == 0 && temp.leavetime == "-")
			cars++;
	}
	f.close();
	int freespace = capacity - cars;
	std::cout << "Cars in parking:" << cars << '\n';
	std::cout << "free space:" << freespace << "\n";
	if (cars == capacity)
		std::cout << "Parking is full..." << '\n';
	system("pause");
	system("cls");
}
void SearchCar() {
	std::string code;
	do {
		std::cout << "Enter code to search : ";
		std::cin >> code;
	} while (!CheckCode(code));
	std::fstream f("D:\\Users\\AS\\Desktop\\log.txt", std::ios::in);
	if (!f) {
		std::cout << "Not find file...\n";
		exit(-1);
	}
	Car car;
	bool found = false;
	while (std::getline(f >> std::ws, car.code, '\t')) {
		std::getline(f >> std::ws, car.time, '\t');
		std::getline(f >> std::ws, car.leavetime, '\t');
		std::getline(f >> std::ws, car.cost, '\n');

		if (car.code == code) {
			std::cout << "Car found..." << std::endl;
			found = true;
			std::cout << "Entry time:" << car.time << "\n";
			std::cout << "Exit time:" << car.leavetime << "\n";
			std::cout << "cost :" << car.cost << "\n";

		}
	}
	if (!found)
		std::cout << "Car not found" << std::endl;
	f.close();
	system("pause");
	system("cls");
}
int Expense(int Totalminutes) {
	std::ifstream f("D:\\Users\\AS\\Desktop\\config.txt", std::ios::in);
	int price30 = 10000, price60 = 15000, price1440 = 50000;
	if (!f) {
		std::cout << "Config file not found...!\n";
		if (Totalminutes <= 30)
			return price30;
		else if (Totalminutes <= 60)
			return price60;
		else
			return price1440;
	}
	else
	{
		int value, price;
		char equalsign;
		while (f >> value >> equalsign >> price)
		{
			if (std::to_string(value) == "capacity")
				capacity = price;
			else if (value == 30)
				price30 = price;
			else if (value == 60)
				price60 = price;
			else if (value == 1440)
				price1440 = price;
		}
		f.close();

		if (Totalminutes <= 30)
			return price30;
		else if (Totalminutes > 30 && Totalminutes <= 60)
			return price60;
		else if (Totalminutes > 60 && Totalminutes <= 1440)
			return price1440;
		else if (Totalminutes > 1440)
		{
			int day = Totalminutes / 1440;
			int x = Totalminutes % 1440;
			int cost = day * price1440;
			if (x <= 30)
				cost += price30;
			else if (x > 30 && x <= 60)
				cost += price60;
			else if (x > 60 && x <= 1440)
				cost += price1440;
			return cost;
		}
	}
	return 0;
}
void CarList() {
	std::fstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "file not found...\n";
	}
	Car car;
	while (std::getline(f >> std::ws, car.code, '\t')) {
		std::getline(f >> std::ws, car.time, '\t');
		std::getline(f >> std::ws, car.leavetime, '\t');
		std::getline(f >> std::ws, car.cost, '\n');
		if (car.leavetime == "-")
			std::cout << car.code << " Is in the Parking" << std::endl;
	}
	f.close();
	system("pause");
	system("cls");
}
void Portaradod() {
	std::fstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "file not found...";
		exit(-1);
	}
	std::string pelak;
	std::string tIn;
	std::string tOut;
	std::string cst;
	Car car[200];
	int count = 0;
	while (std::getline(f >> std::ws, pelak, '\t')) {
		std::getline(f >> std::ws, tIn, '\t');
		std::getline(f >> std::ws, tOut, '\t');
		std::getline(f >> std::ws, cst, '\n');
		bool found = false;
		for (int i = 0; i < count; i++) {
			if (car[i].code == pelak) {
				car[i].taradod++;
				found = true;
				break;
			}
		}
		if (!found) {
			car[count].code = pelak;
			car[count].taradod = 1;
			count++;
		}
	}
	f.close();
	for (int i = 0; i < count - 1; i++) {
		for (int j = i + 1; j < count; j++) {
			if (car[j].taradod > car[i].taradod) {
				Car temp = car[i];
				car[i] = car[j];
				car[j] = temp;
			}
		}
	}
	int n;
	if (count < 3)
		n = count;
	else
		n = 3;
	for (int i = 0; i < n; i++) {
		std::cout << car[i].code << "\t" << car[i].taradod << std::endl;
	}
}
void Report() {
	std::ifstream f("D:\\Users\\AS\\Desktop\\log.txt");
	if (!f) {
		std::cout << "file not found..\n";
		return;
	}
	Car car;
	std::string pelak[200];
	int pelakCount[200] = { 0 };
	int DailyIncomeReport = 0;
	int WeeklyIncomeReport = 0;
	int MonthlyIncomeReport = 0;
	int carcount = 0;
	while (std::getline(f >> std::ws, car.code, '\t')) {
		std::getline(f >> std::ws, car.time, '\t');
		std::getline(f >> std::ws, car.leavetime, '\t');
		std::getline(f >> std::ws, car.cost, '\n');
		bool found = false;
		for (int i = 0; i < carcount; i++) {
			if (car.code == pelak[i]) {
				pelakCount[i]++;
				found = true;
				break;
			}
		}
		if (!found) {
			pelak[carcount] = car.code;
			pelakCount[carcount] = 1;
			carcount++;
		}
		if (car.cost == "-" || car.cost.empty() || car.cost == "0")
			continue;
		std::stringstream nowStream(getCurrentFormattedTime());
		std::string dateIn, timeIn;
		nowStream >> dateIn >> timeIn;

		std::string dateOut, timeOut;
		std::stringstream ssOut(car.leavetime);
		ssOut >> dateOut >> timeOut;

		int yearIn, monthIn, dayIn;
		int yearOut, monthOut, dayOut;
		char dash, colon;
		std::stringstream din(dateIn);
		din >> yearIn >> dash >> monthIn >> dash >> dayIn;

		std::stringstream dout(dateOut);
		dout >> yearOut >> dash >> monthOut >> dash >> dayOut;

		int hourIn, minIn, secondIn;
		int hourOut, minOut, secondOut;
		std::stringstream tOut(timeOut);
		tOut >> hourOut >> colon >> minOut >> colon >> secondOut;

		std::stringstream tIn(timeIn);
		tIn >> hourIn >> colon >> minIn >> colon >> secondIn;
		int FinalTime = (std::abs(dayIn - dayOut) * 86400 + std::abs(hourIn - hourOut) * 3600 +
			std::abs(minIn - minOut) * 60 + std::abs(secondIn - secondOut));

		int cost = std::stoi(car.cost);


		if (0 <= FinalTime && FinalTime <= 86400)
			DailyIncomeReport += cost;
		if (0 <= FinalTime && FinalTime <= 604800)
			WeeklyIncomeReport += cost;
		if (0 <= FinalTime && FinalTime <= 2592000)
			MonthlyIncomeReport += cost;

	}

	f.close();

	std::cout << "DailyIncomeReport = " << DailyIncomeReport << "\n";
	std::cout << "WeeklyIncomeReport = " << WeeklyIncomeReport << "\n";
	std::cout << "MonthlyIncomeReport = " << MonthlyIncomeReport << "\n";


	for (int i = 0; i < carcount - 1; i++) {
		for (int j = i + 1; j < carcount; j++) {
			if (pelakCount[j] > pelakCount[i]) {
				int tempCount = pelakCount[i];
				pelakCount[i] = pelakCount[j];
				pelakCount[j] = tempCount;

				std::string tempCode = pelak[i];
				pelak[i] = pelak[j];
				pelak[j] = tempCode;
			}
		}
	}
	int n;
	if (carcount < 3)
		n = carcount;
	else
		n = 3;

	for (int i = 0; i < n; i++) {
		std::cout << pelak[i] << "=" << pelakCount[i] << std::endl;
	}
	system("pause");
	system("cls");
}
void Setting()
{
	int x = 4;
	std::cout << "1 Change capacity\n";
	std::cout << "2 Change 30price\n";
	std::cout << "3 Change 60price\n";
	std::cout << "4 Change 1440price\n";
	do {
		std::cout << "Enter number:";
		std::cin >> x;
	} while (x < 1 || x>4);
	system("cls");
	if (x == 1)
	{
		std::cout << "Enter new capacity:";
		std::cin >> capacity;
	}
	if (x == 2)
	{
		std::cout << "Enter new price for 30min:";
		std::cin >> price30;
	}
	if (x == 3)
	{
		std::cout << "Enter new price for 60min:";
		std::cin >> price60;
	}if (x == 4)
	{
		std::cout << "Enter new price for 1440min:";
		std::cin >> price1440;
	}
	std::ofstream f("D:\\Users\\AS\\Desktop\\config.txt");
	if (!f)
	{
		std::cout << "file not found...";
		exit(-1);
	}
	system("cls");
	std::cout << "capacity:" << capacity << std::endl;
	std::cout << "30:" << price30 << std::endl;
	std::cout << "60:" << price60 << std::endl;
	std::cout << "1440:" << price1440 << std::endl;
	f << "capacity=" << capacity << std::endl;
	f << "30=" << price30 << std::endl;
	f << "60=" << price60 << std::endl;
	f << "1440=" << price1440 << std::endl;
	f.close();
	system("pause");
	system("cls");
}
