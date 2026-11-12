/* Copyright (C) 2015 Mike Fleetwood
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, see <http://www.gnu.org/licenses/>.
 */


/* SWRaid_Info
 *
 * Cache of information about active RAID array members as read from
 * /proc/mdstat and managed by mdadm.  This will include active Linux
 * Software RAID arrays, which are always managed by mdadm; and active
 * IMSM and DDF type Firmware / BIOS / ATARAID arrays only when
 * activated by mdadm rather than dmraid.
 */

#ifndef GPARTED_SWRAID_INFO_H
#define GPARTED_SWRAID_INFO_H


#include "BlockSpecial.h"
#include "Utils.h"

#include <glibmm/ustring.h>
#include <vector>


namespace GParted
{


struct SWRaid_Member
{
	BlockSpecial  member;
	FSType        fstype = FS_UNKNOWN;
	Glib::ustring array;
	Glib::ustring uuid;
	Glib::ustring label;
	bool          active = false;
};

class SWRaid_Info
{
public:
	static void load_cache();
	static bool is_member( const Glib::ustring & member_path );
	static bool is_member_active( const Glib::ustring & member_path );
	static FSType get_fstype(const Glib::ustring& member_path);
	static const Glib::ustring& get_array(const Glib::ustring& member_path);
	static const Glib::ustring& get_uuid(const Glib::ustring& member_path);
	static const Glib::ustring& get_label(const Glib::ustring& member_path);

private:
	static void initialise_if_required();
	static void set_command_found();
	static void load_swraid_info_cache();
	static SWRaid_Member & get_cache_entry_by_member( const Glib::ustring & member_path );

	static bool cache_initialised;
	static std::vector<SWRaid_Member> swraid_info_cache;
};


}  // namespace GParted


#endif /* GPARTED_SWRAID_INFO_H */
