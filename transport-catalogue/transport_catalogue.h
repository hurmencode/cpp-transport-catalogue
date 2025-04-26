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
	std::string_view stop_name;
	Coordinates coordinates;
};

struct Bus{
	std::string_view name;
	std::vector<const Stop*> stops;
};

struct Info{
	std::string_view name;
	std::size_t stops_on_route;
	std::size_t unique_stops;
	double route_lengh;
};

class TransportCatalogue {
	public:
	
	void AddStop(std::string_view stop_name, const Coordinates& coordinates);
	const Stop* FindStop(std::string_view stop_name) const;
	
	void AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops);
	const Bus* FindBus(std::string_view bus_name) const;

	const Info* GetInfoRoute(std::string_view request) const;
	
	double GetBusDistance(const Bus* bus) const;
	
	std::unordered_set<std::string_view> GetBusesOfStop(const Stop& stop) const;
	
	private:
	
	void FillStopnameToBus(const Bus* bus);
	
	std::deque<Stop> all_stops_;
	std::unordered_map<std::string_view, const Stop*, std::hash<std::string_view> > stopname_to_stop_;
	
	std::deque<Bus> all_buses_;
	std::unordered_map<std::string_view, const Bus*, std::hash<std::string_view>> busname_to_bus_;

	std::deque<Info> all_info_ruote;
	std::unordered_map<std::string_view, const Info* , std::hash<std::string_view>> info_route;

	std::unordered_map<const Stop*, std::unordered_set<std::string_view>> stop_to_busname_;
};
}