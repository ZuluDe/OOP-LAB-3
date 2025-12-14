#include <iostream>
#include <fstream>
#include <map>
#include <cstdlib>
#include <ctime>

using namespace std;


class SBase {
public:
    virtual int Get() = 0;
    virtual ~SBase() {};
};


class SFile : public SBase {
private:
    ifstream file;
public:
    SFile(const char* name) {
        file.open(name);

        if (!file.is_open()) {
            cout << "Reading error!" << endl;
        }
    }

    ~SFile() {
        if (file.is_open()) {
            file.close();
        }
    }

    int Get() override {
        int value;

        if (file >> value) {
            return value;
        }

        return -1;
    }
};


class SKbrd : public SBase {
public:
    int Get() override {
        cout << "Input:";

        int value;
        cin >> value;
        return value;
    }
};


class SQueue : public SBase {
private:
    int* queue;
    int len;
    int now;
public:
    SQueue(int len_ = 3) {
        len = len_;
        now = 0;

        queue = new int[len];

        for (int i = 0; i < len; i++) {
            queue[i] = rand() % 1000;
        }
    }

    SQueue(const SQueue& other) {
        len = other.len;
        now = other.now;

        queue = new int[len];

        for (int i = 0; i < len; i++) {
            queue[i] = other.queue[i];
        }
    }

    SQueue& operator=(const SQueue& other) {
        if (this == &other) {
            return *this;
        }
        
        delete[] queue;

        len = other.len;
        now = other.now;

        queue = new int[len];
        for (int i = 0; i < len; i++) {
            queue[i] = other.queue[i];
        }

        return *this;
    }

    ~SQueue() {
        delete[] queue;
    }

    int Get() override {
        if (now < len) {
            return queue[now++];
        }
        return -1;
    }
};


class Freq {
protected:
    map<int, int> fre;
    int sum;
public:
    Freq() {
        sum = 0;
    }

    virtual ~Freq() {}

    virtual void Calc(SBase& sb) {
        fre.clear();
        sum = 0;

        int value;

        while ((value = sb.Get()) >= 0) {
            fre[value]++;
            sum += value;
        }
    }

    friend ostream& operator<<(ostream& os, const Freq& f) {
        for (auto it = f.fre.begin(); it != f.fre.end(); ++it) {
            os << "Num: " << it->first
                << ", count: " << it->second << endl;
        }
        os << "Sum: " << f.sum << endl;
        return os;
    }

};


class Diap : public Freq {
private:
    int min;
    int max;
    int count;
public:
    Diap() {
        min = 0;
        max = 0;
        count = 0;
    }

    void Calc(SBase& source) override {
        count = 0;

        bool first = true;

        int value;

        while ((value = source.Get()) >= 0) {
            if (first) {
                min = max = value;
                first = false;
            }
            else {
                if (value < min) min = value;
                if (value > max) max = value;
            }
            count++;
        }
    }

    friend ostream& operator<<(ostream& os, const Diap& d) {
        if (d.count > 0) {
            os << "Min: " << d.min << endl;
            os << "Max: " << d.max << endl;
            os << "Count: " << d.count << endl;
        }
        else {
            os << "No data" << endl;
        }
        return os;
    }
};


int main() {
    ofstream file1("numbers.txt");
    file1 << "10\n20\n30\n20\n10\n10\n40\n";
    file1.close();

    cout << "File" << endl;

    SFile file2("numbers.txt");
    Freq freq1;
    freq1.Calc(file2);
    cout << freq1 << endl;

    cout << "Queue" << endl;

    SQueue queue1(10);
    Diap diap1;
    diap1.Calc(queue1);
    cout << diap1 << endl;

    cout << "Virtual" << endl;

    SBase* source1 = new SQueue(8);
    Freq* freq2 = new Freq();
    freq2->Calc(*source1);
    cout << *freq2 << endl;
    delete freq2;
    delete source1;

    cout << "Unvirtual" << endl;

    SQueue queue2(5);
    Freq freq3;
    freq3.Freq::Calc(queue2);
    cout << freq3 << endl;

    cout << "Keys" << endl;

    SKbrd kbrd1;
    Diap diap2;
    diap2.Calc(kbrd1);
    cout << diap2 << endl;

    return 0;
}