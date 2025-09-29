#pragma once

#include <deque>
#include <set>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "domain.h"

namespace catalogue{

class TransportCatalogue {
	public:
	
	void AddStop(std::string_view stop_name, const geo::Coordinates& coordinates);
	const Stop* FindStop(std::string_view stop_name) const;
	
	void AddBus(std::string_view bus_name, const std::vector<std::string_view>& stops, bool is_roundtrip);
	const Bus* FindBus(std::string_view bus_name) const;

	const Info* GetInfoRoute(std::string_view request) const;
	
	std::set<std::string_view> GetBusesOfStop(const Stop& stop) const;

	void SetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs, int distance);
	int GetStopsDistance(const Stop* stop_lhs, const Stop* stop_rhs)const;

	std::vector<const Bus*> GetAllNonEmptyRoutes() const;
    std::vector<const Stop*> GetAllNonEmptyStops() const;
	
	// const std::deque<Bus>& GetAllBuses() const;
	// const std::deque<Stop>& GetAllStops() const;

	private:
	void AddInfoRoute(std::string_view bus_name, const std::vector<std::string_view>& stops);
	size_t UniqueStopsCount(std::string_view bus_number) const;
	LenghRoute GetBusDistAndCurvature(const Bus* bus)const;

	void FillStopnameToBus(const Bus* bus);
	
	std::deque<Stop> all_stops_;
	std::unordered_map<std::string_view, Stop*, std::hash<std::string_view> > stopname_to_stop_;
	
	std::deque<Bus> all_buses_;
	std::unordered_map<std::string_view, Bus*, std::hash<std::string_view>> busname_to_bus_;

	std::deque<Info> all_info_route_;
	std::unordered_map<std::string_view, Info* , std::hash<std::string_view>> info_route_;

	std::unordered_map<const Stop*, std::set<std::string_view>> stop_to_busname_;

	std::unordered_map<std::pair<const Stop*, const Stop*>, int, StopsPairHasher> stops_distances_;
};
}