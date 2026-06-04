/*
 * This file is part of the ZoneMinder Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "zm_catch2.h"

#include "zm_zone_stats.h"

TEST_CASE("ZoneStats: construction") {
  ZoneStats stats(42);

  REQUIRE(stats.zone_id_ == 42);
  REQUIRE(stats.pixel_diff_ == 0);
  REQUIRE(stats.alarm_pixels_ == 0);
  REQUIRE(stats.alarm_filter_pixels_ == 0);
  REQUIRE(stats.alarm_blob_pixels_ == 0);
  REQUIRE(stats.alarm_blobs_ == 0);
  REQUIRE(stats.min_blob_size_ == 0);
  REQUIRE(stats.max_blob_size_ == 0);
  REQUIRE(stats.alarm_box_.Lo() == Vector2(0, 0));
  REQUIRE(stats.alarm_box_.Hi() == Vector2(0, 0));
  REQUIRE(stats.alarm_centre_ == Vector2(0, 0));
  REQUIRE(stats.score_ == 0);
}

TEST_CASE("ZoneStats: Reset") {
  ZoneStats stats(1);

  stats.pixel_diff_ = 100;
  stats.alarm_pixels_ = 50;
  stats.alarm_filter_pixels_ = 30;
  stats.alarm_blob_pixels_ = 20;
  stats.alarm_blobs_ = 5;
  stats.min_blob_size_ = 10;
  stats.max_blob_size_ = 200;
  stats.score_ = 75;

  REQUIRE(stats.pixel_diff_ == 100);
  REQUIRE(stats.alarm_pixels_ == 50);
  REQUIRE(stats.score_ == 75);

  stats.Reset();

  REQUIRE(stats.zone_id_ == 1);
  REQUIRE(stats.pixel_diff_ == 0);
  REQUIRE(stats.alarm_pixels_ == 0);
  REQUIRE(stats.alarm_filter_pixels_ == 0);
  REQUIRE(stats.alarm_blob_pixels_ == 0);
  REQUIRE(stats.alarm_blobs_ == 0);
  REQUIRE(stats.min_blob_size_ == 0);
  REQUIRE(stats.max_blob_size_ == 0);
  REQUIRE(stats.alarm_box_.Lo() == Vector2(0, 0));
  REQUIRE(stats.alarm_box_.Hi() == Vector2(0, 0));
  REQUIRE(stats.alarm_centre_ == Vector2(0, 0));
  REQUIRE(stats.score_ == 0);
}

TEST_CASE("ZoneStats: different zone ids") {
  ZoneStats stats0(0);
  ZoneStats stats1(1);
  ZoneStats statsNeg(-1);

  REQUIRE(stats0.zone_id_ == 0);
  REQUIRE(stats1.zone_id_ == 1);
  REQUIRE(statsNeg.zone_id_ == -1);
}
