#pragma once

#include <map>

// Addresses banned by the query limiter or by reu_ban. isBanned runs for every incoming packet, and a
// flood from spoofed sources can ban thousands of addresses: a map keyed by the address in host order
// (the order of reu_bans). Not std::unordered_map: it needs GLIBCXX_3.4.18, more than glibc_test.sh allows.
class CQueryBanlist
{
public:
	void addBan(uint32_t ip, uint32_t time, int pps);
	void addBan(uint32_t ip, uint32_t time);
	bool removeBan(uint32_t ip);
	bool isBanned(uint32_t ip) const { return !m_bans.empty() && contains(ip); }	// every packet: no call while no address is banned
	void removeExpired(uint32_t realtime);
	void print();

private:
	struct ban_t
	{
		uint32_t end;
		int pps;
	};

	void add(uint32_t ip, uint32_t time, int pps);
	bool contains(uint32_t ip) const;

	std::map<uint32_t, ban_t> m_bans;
	uint32_t m_firstEnd = UINT32_MAX;	// no ban ends before this time: removeExpired skips the walk
};
