#include "domain.h"

using namespace catalogue;

size_t StopsPairHasher::operator()(const std::pair<const Stop *, const Stop *>& stops) const {
    if (stops.first->coordinates != stops.second->coordinates){
        return salt_ * hasher_(stops.first->stop_name) + hasher_(stops.second->stop_name);
    }

    return hasher_(stops.first->stop_name) + hasher_(stops.second->stop_name);
}