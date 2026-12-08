#ifndef CATALOGUEACT_H
#define CATALOGUEACT_H

#include <vector>
#include <string>
#include "ActionACT.h"

using namespace std;

class CatalogueACT
{
private:
    vector<ActionACT> actions;

public:
    void initialiserCatalogue();
    ActionACT* chercherAction(string id);
    void afficherActions(vector<string> ids);
};

#endif
