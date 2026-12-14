#ifndef VEG_CHEF_H
#define VEG_CHEF_H

#include "Chef.h"

class VegChef : public Chef {
public:
    VegChef(const std::string& id, int speed);
    std::string typeName() const override;
};

#endif