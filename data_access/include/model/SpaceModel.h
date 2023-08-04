#pragma once

#include <string>
#include <iostream>

using namespace std;

namespace DataAccess
{
    struct SpaceModel
    {

        SpaceModel()
        {
            cout << "Space constructor" << endl;
        }

        SpaceModel(int id,
                   string name,
                   int parentId,
                   string description,
                   string createDateTime)
            : id(id), name(name), parentId(parentId), description(description), createDateTime(createDateTime)
        {
            cout << "Space constructor  id = " << id << endl;
        }

        ~SpaceModel()
        {
            cout << "Space destructor  id = " << id << endl;
        }
        int id;
        string name;
        int parentId;
        string description;
        string createDateTime;
    };
}
