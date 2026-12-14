#ifndef NORMAL_CHEF_H
#define NORMAL_CHEF_H

#include "Chef.h"

class NormalChef : public Chef {
public:
    NormalChef(const std::string& id, int speed);
    std::string typeName() const override;
};

#endif