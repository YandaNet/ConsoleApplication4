#include <iostream>
#include <vector>
#include <fstream>
#include <cassert>
using namespace std;



class Repository {
private:
    vector<int> data;
public:
    void add(int item) {
        data.push_back(item);
    }

    void remove(int item) {
        for (auto it = data.begin(); it != data.end(); ++it) {
            if (*it == item) {
                data.erase(it);
                return;
            }
        }
    }

    

    void saveToFile(string filename) const {
        ofstream file(filename);
        for (const auto& item : data) {
            file << item << endl;
        }
        file.close();
    }

    void loadFromFile(string filename) {
        ifstream file(filename);
        data.clear();

        int item;
        while (file >> item) {
            data.push_back(item);
        }
        file.close();
    }

    size_t size() const {
        return data.size();
    }
};

int main() {
    Repository repo;

    repo.add(10);
    repo.add(20);
    repo.add(30);
    repo.add(40);
    assert(repo.size() == 4);

    repo.remove(20);
    repo.remove(40);
    repo.remove(999); 
    repo.remove(10);
    assert(repo.size() == 1);



    repo.saveToFile("data.txt");

    Repository repo2;
    repo2.loadFromFile("data.txt");
    assert(repo2.size() == repo.size());

   
}
