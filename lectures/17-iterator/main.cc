import <iostream>;
import list;
using namespace std;

int main() {
  List mylist;
  mylist.addToFront(1);
  mylist.addToFront(2);
  mylist.addToFront(3);

  for (auto it = mylist.begin(); it != mylist.end(); ++it) {
    cout << *it << endl;
  }

  cout << endl;

  for (auto &n : mylist) {
    ++n;
    cout << n << endl;
  }

  cout << endl;

  for (auto n : mylist) {
    cout << n << endl;
  }
}
