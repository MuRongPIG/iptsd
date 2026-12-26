// SPDX-License-Identifier: GPL-2.0-or-later

#ifndef IPTSD_APPS_DAEMON_PEN_FILTER_HPP
#define IPTSD_APPS_DAEMON_PEN_FILTER_HPP

#include <ipts/samples/stylus.hpp>

#include <algorithm>
#include <cmath>
#include <optional>

namespace iptsd::apps::daemon {

class PenFilter {
	using Pen = ipts::samples::Stylus;

	Pen m_last {};
	bool m_pending_lift = false;

public:
	std::optional<Pen> input(Pen pen, f64 width_cm, f64 height_cm)
	{
		// Debounce a single loss of proximity or contact during a pen stroke.
		if ((!pen.proximity || !pen.contact) && m_last.contact && !m_last.rubber &&
		    !pen.rubber && !m_pending_lift) {
			m_pending_lift = true;
			return std::nullopt;
		}

		m_pending_lift = false;
		if (pen.proximity && pen.contact && m_last.contact && !pen.rubber && !m_last.rubber)
			smooth(pen, width_cm, height_cm);

		m_last = pen;
		return pen;
	}

private:
	void smooth(Pen &pen, f64 width_cm, f64 height_cm) const
	{
		constexpr f64 MIN_GAIN = 0.32;
		constexpr f64 GAIN_PER_MM = 0.85;
		const f64 dx = pen.x - m_last.x;
		const f64 dy = pen.y - m_last.y;
		const f64 mm = 10 * std::hypot(width_cm * dx, height_cm * dy);
		const f64 gain = std::min(1.0, MIN_GAIN + mm * GAIN_PER_MM);

		pen.x = m_last.x + gain * dx;
		pen.y = m_last.y + gain * dy;
	}
};

} // namespace iptsd::apps::daemon

#endif // IPTSD_APPS_DAEMON_PEN_FILTER_HPP
