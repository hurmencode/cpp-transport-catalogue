#pragma once

#include <deque>
#include <set>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "geo.h"

namespace catalogue{
struct Stop{
	std::string stop_name;
	Coordinates coordinates;
};

struct Bus{
	std::string name;
	std::vector<const Stop*> stops;
};

struct Info{
	std::string_view name;
	std::size_t stops_on_route;
	std::size_t unique_stops;
	int route_lengh;
	double curv;
};

struct LenghRoute{
	int lengh;
	double curvature;
};

class TransportCatalogue {
	public:
	
	void AddStop(std::string_view stop_name, const Coordinates& coordinates);
	const Stop* FindStop(std::string_view stop_name) const;
	
	void AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops);
	const Bus* FindBus(std::string_view bus_name) const;
	void AddInfoRoute(std::string_view bus_name, const std::vector<std::string_view>& stops);

	const Info* GetInfoRoute(std::string_view request) const;

	LenghRoute GetBusDistAndCurvature(const Bus* bus)const;
	
	std::unordered_set<std::string_view> GetBusesOfStop(const Stop& stop) const;

	void SetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs, int distance);
	int GetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs)const;
	
	private:
	
	void FillStopnameToBus(const Bus* bus);

	struct StopsDistanceHasher {
        size_t operator()(const std::pair <const Stop*, const Stop*> stops) const {
            size_t stop_first_hash = std::hash<const void*>{}(stops.first);
            size_t stop_second_hash = std::hash<const void*>{}(stops.second);
            return stop_first_hash + stop_second_hash; 
        }
    };
	
	std::deque<Stop> all_stops_;
	std::unordered_map<std::string_view, const Stop*, std::hash<std::string_view> > stopname_to_stop_;
	
	std::deque<Bus> all_buses_;
	std::unordered_map<std::string_view, const Bus*, std::hash<std::string_view>> busname_to_bus_;

	std::deque<Info> all_info_route;
	std::unordered_map<std::string_view, const Info* , std::hash<std::string_view>> info_route;

	std::unordered_map<const Stop*, std::unordered_set<std::string_view>> stop_to_busname_;

	std::unordered_map<std::pair<const Stop*, const Stop*>, int, StopsDistanceHasher> stops_distances_;
};
}