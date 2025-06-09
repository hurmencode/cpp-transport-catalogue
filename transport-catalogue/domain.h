#pragma once

#include <cstddef>
#include <utility>
#include <string>
#include <string_view>
#include <vector>
#include <set>

#include "geo.h"

namespace catalogue{
struct Bus;
struct Stop{
	std::string stop_name;
	geo::Coordinates coordinates;
	std::vector<const Bus*> routes;
};

struct Bus{
	std::string name;
	std::vector<const Stop*> stops;
    bool is_roundtrip = false;
};

struct Info{
	std::string name;
	std::size_t stops_on_route;
	std::size_t unique_stops;
	int route_lengh;
	double curv;
};

struct LenghRoute{
	int lengh;
	double curvature;
};

struct StopsPairHasher {
    size_t operator()(const std::pair<const Stop *, const Stop *>& stops) const;
    static constexpr int salt_ = 10;
    std::hash<std::string> hasher_;
};

}