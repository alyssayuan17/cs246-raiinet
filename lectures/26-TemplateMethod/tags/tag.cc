#include <iostream>
using namespace std;

class PriceTag{
	virtual string label() = 0;
	virtual string price() = 0;
	virtual string currency() = 0;
  public:
	string tag() { return label() + price() + currency();}
};

class Gucci : public PriceTag {
	string label() { return "Gucci ";}
	string price() { return "100,000 ";}
	string currency() {return "€";}
};


class JoeFresh : public PriceTag {
	string label() { return "JoeFresh ";}
	string price() { return "$10 ";}
	string currency() {return "CDN";}
};

class Personal : public PriceTag {
	string l, p, c;
  public:
	void setL(string s){ l = s;}
	void setP(string s){ p = s;}
	void setC(string s){ c = s;}
	
	string label() { return l + " ";}
	string price() { return p + " ";}
	string currency() {return c;}

	Personal() {
		string s;
		cout << "What label: ";
		cin >> s;
		setL(s);

		cout << "What price: ";
		cin >> s;
		setP(s);

		cout << "What currency: ";
		cin >> s;
		setC(s);
	}
};

int main(){
	Gucci g;
	JoeFresh j;
	cout << g.tag() << endl << j.tag() << endl;
	Personal p;
	cout << p.tag() << endl;
}

