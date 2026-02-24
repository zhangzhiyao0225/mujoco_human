#ifndef SIGLETON_H
#define SIGLETON_H

#include <string>
#include <map>
using namespace std;

template <typename T>
class Sigleton
{
public:
    static T *Instance()
    {
        static T t;
        return &t;
    }

    static T *Instance(string name)
    {
        static map<string, void *> mapInstances;
        map<string, void *>::iterator it = mapInstances.find(name);
        if (it != mapInstances.end())
        {
            return (T *)it->second;
        }
        else
        {
            T *pObj = new T();
            mapInstances.insert(std::make_pair(name, pObj));
            return pObj;
        }
    }

protected:
    Sigleton();
};

#endif // SIGLETON_H
