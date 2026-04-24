#include<iostream>
#include<cstring>
using namespace std;
class Gadget {
private:
	int code;
	char* name;
	bool isActive;
	static int gadgetCount;
public:
	Gadget()
	{
		code = 0;
		name = new char[3];
		name[0]='u';
		name[1] = 'n';
		name[2] = '\0';
		isActive =true;
		gadgetCount++;
	}
	Gadget(int code, const char* name, bool isActive)
	{
		this->code = code;
		int len=strLength(name);
		this->name = new char[len + 1];
		strCopy(this->name, name);
		this->isActive = isActive;
		gadgetCount++;
	}
	Gadget(const Gadget& other)
	{
		code = other.code;
		int len = strLength(other.name);
		name = new char[len + 1];
		strCopy(name, other.name);
		
		isActive = other.isActive;
		gadgetCount++;
	}

	Gadget(Gadget&& other)
	{
		code = other.code;
		name = other.name;
		isActive = other.isActive;
		other.name = nullptr;
		gadgetCount++;
	}


	~Gadget()
	{
		delete[]name;
		gadgetCount--;
	}
	Gadget& setCode(int c)
	{
		code = c;
		return *this;
	}
	Gadget& setName(const char* n)
	{
		delete[] name;
		int len = strLength(n);
		name = new char[len + 1];
		for (int i = 0;n[i] != '\0';i++) {
			name[i] = n[i];
		}
		name[len] = '\0';
		return *this;
	}
	Gadget& setActive(bool status)
	{
		isActive = status;
		return *this;
	}
	int getCode() const {
		return code;
	}
	const char* getName() const {
		return name;
	}
	bool getActive() const
	{
		return isActive;
	}
	void display() const  {
		cout << "Gadget ID:" << code << "|" << "Name:"
			<< name << '|' << "Active:" << isActive << endl;
	}
	static int strLength(const char* str) {
		int l=0;
		while (str[l] != '\0') { l++; }
		return l;
	}

	static void strCopy(char* dest, const char* src)
	{
		int i = 0;
		while (src[i] != '\0') {
			dest[i] = src[i];
			i++;
		}
		dest[i] = '\0';
	
	}
	static void getGadgetCount()
	{
		cout << gadgetCount;
	}
};
int Gadget::gadgetCount =0;

class VIPHuman {
private:
	char* name;
	Gadget gadget;
public:
	VIPHuman()
	{
		name = new char[3];
		name[0] = 'u';
		name[1] = 'n';
		name[2] = '\0';
	}
	VIPHuman(const char* n, int code, const char* gname, bool isActive):gadget(code,gname,isActive)
	{
		name = new char[strlen(n) + 1];
		Gadget::strCopy(name, n);
		
	}

	~VIPHuman()
	{
		delete[] name;
	}
	VIPHuman& setName(const char* n)
	{
		delete[]name;
		name = new char[strlen(n) + 1];
		Gadget::strCopy(name, n);
		return *this;
	}
	VIPHuman& setGadget(int code, const char* gname, bool isActive)
	{
		((gadget.setCode(code)).setName(gname)).setActive(isActive);
		return *this;
	}
	const char* getname()const
	{
		return name;
	}
	const Gadget* Getgadget()const
	{
		return &gadget;
	}
	void dispaly() {
		cout << "VIPHuman:" << name << endl;
		cout << "Gadget details:" << endl;
		gadget.display();
	}
};
class Human {
private:
	char* name;
	Gadget* gadget;
public:
	Human() {
		name = new char[3];
		name[0] = 'u';
		name[1] = 'n';
		name[2] = '\0';
		gadget = nullptr;
	}
	Human(const char* name, Gadget&g) {
		this->name = new char[strlen(name) + 1];
		Gadget::strCopy(this->name, name);
		gadget =& g;
	}
	~Human() {
		delete[] name;
	}
	Human& setName(const char* n) {
		delete[]name;
		this->name = new char[strlen(n) + 1];
		Gadget::strCopy(this->name, n);
		return *this;
	}
	Human& setGadget( Gadget& g)
	{
		gadget = &g;
		return *this;
	}
	const char* getname()const
	{
		return name;
	}
	const Gadget* Getgadget()const
	{
		return gadget;
	}
	void dispaly() {
		cout << "Human:" << name << endl;
		cout << "Owned Gadget:" << endl;
			gadget->display();
	}
};
class Robots {
private:
	char* name;
	Gadget ownedGadgets[10];
	int ownedcount=0;
	Gadget* sharedGadgets[5];
	int sharedcount=0;
public:
	Robots() {
		name = new char[8];
		Gadget::strCopy(name, "Unknown");
		ownedcount = 0;
		sharedcount = 0;
		for (int i = 0; i < 5; i++)
			sharedGadgets[i] = nullptr;
	}
	Robots(const char* n) {
		this->name = new char[strlen(n) + 1];
		Gadget::strCopy(this->name, n);
		ownedcount = 0;
		sharedcount = 0;
		for (int i = 0; i < 5; i++)
			sharedGadgets[i] = nullptr;
	}
	Robots& setName(const char*n) {
		delete[] name;
		this->name = new char[strlen(n) + 1];
		Gadget::strCopy(this->name, n);
		return *this;
	}
	Robots& addOwnedGadget(int code,const char* name, bool isActive) {
		if (ownedcount >10 )
			return *this;
		this->ownedGadgets[ownedcount].setCode(code);
		this->ownedGadgets[ownedcount].setName(name);
		this->ownedGadgets[ownedcount].setActive(isActive);
		ownedcount++;
		return *this;
	}

	Robots& addSharedGadget(Gadget* g) {
		if (sharedcount >= 5) {
			cout << "Cannot add more shared gadgets. Max limit (5) reached"<<endl;
			return *this;
		}
		if (g == nullptr) {
			cout << "Cannot add null gadget!\n";
			return *this;
		}
		sharedGadgets[sharedcount] = g;
		sharedcount++;
		return *this;
	}
	const char* getname()const
	{
		return name;
	}
	void display() const {
		cout << "Robot Name: " << name << "\n";

		cout << "Owned Gadgets:\n";
		if (ownedcount == 0)
			cout << "  None\n";
		for (int i = 0; i < ownedcount; i++) {
			cout << "  - ";
			ownedGadgets[i].display();
		}

		cout << "Shared Gadgets:\n";
		if (sharedcount == 0)
			cout << "  None\n";
		for (int i = 0; i < sharedcount; i++) {
			cout << "  - ";
			sharedGadgets[i]->display();
		}
	}
};
int main() {
	int n;
	do {
		cout << "How many Gadgets do you wan to create:" << endl;
		cin >> n;
	} while (n < 0);
	Gadget* gadgets = new Gadget[n];
	for (int i = 0;i < n;i++)
	{
		int cod;
		do {
			cout << "enter a code for Gdaget:" << i+1<<endl;
			cin >> cod;
		} while (cod < 0);
		cin.ignore();
		char c[100];
		cout << "Enter a name for gadget" << i + 1 << endl;
		cin.getline(c, 100);
		bool isActive;
		cout << "Enter a status true(active) or false for" << i + 1 << endl;
		cin >> isActive;
		(gadgets[i].setCode(cod)).setName(c).setActive(isActive);
		cin.ignore();
	}
	cout << "\t All Gadgets\n";
	for (int i = 0;i < n;i++)
	{
		gadgets[i].display();
	}
	Human shizuka("Shizuka", gadgets[0]);
	Human suneo("Suneo", gadgets[1]);
	VIPHuman Nobita("Nobita", 301, "Anywhere Door", true);
	Robots Doremon("Doremon");
	Doremon.addOwnedGadget(201, "Big Light", true);
	Doremon.addOwnedGadget(202, "Small light", true);
	Doremon.addSharedGadget(&gadgets[2]);
	shizuka.dispaly();
	suneo.dispaly();
	Nobita.dispaly();
	Doremon.display();
	Gadget::getGadgetCount();
	delete[]gadgets;
	return 0;
}