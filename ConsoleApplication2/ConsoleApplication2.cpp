#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;


template <typename T>
class Cache
{
public:
    void put(const T& elem) { data_.push_back(elem); }
    Cache& operator+=(const T& elem) { put(elem); return *this; }
    bool contains(const T& elem) const
    {
        for (const T& x : data_)
            if (x == elem) return true;
        return false;
    }

protected:
    vector<T> data_;
};


template <>
class Cache<string>
{
public:
    void put(const string& elem)
    {
        if (data_.size() == 100)
            throw runtime_error("Cache<string> overflow: 100 strings already stored");
        data_.push_back(elem);
    }
    Cache& operator+=(const string& elem) { put(elem); return *this; }

    bool contains(const string& elem) const
    {
        if (elem.empty()) return false;
        char first = elem[0];
        for (const string& x : data_)
            if (!x.empty() && x[0] == first) return true;
        return false;
    }

private:
    vector<string> data_;
};


int main()
{
    Cache<int> cache;
    cache.put(1);
    cache.put(2);
    cache.put(3);
    cache += 5;

    Cache<string> voc;
    voc.put("ok");
    cout << voc.contains("only") << endl;   
    cout << cache.contains(5) << endl;  
    return 0;
}