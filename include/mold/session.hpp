struct Session {
	std::array<char, kSessionLen> bytes{};

	static Session from_string(std::string_view s);		//pad with ' ', truncate if > 10
	static Session from_wire(const std::byte* p);		//copy 10 bytes
	void write_to(std::byte* p) const;
	std::string_view view() const;
	friend bool operator==(const Session&, const Session&) = default;
};
