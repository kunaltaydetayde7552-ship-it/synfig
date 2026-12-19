/* Regression test for Synfig issue #3853. */

#include "test_base.h"

#include <Magick++.h>

#include <cstdio>
#include <list>
#include <string>

#include <synfig/filesystemnative.h>
#include <synfig/renddesc.h>

#include "../src/modules/mod_magickpp/mptr_magickpp.h"

int main(int argc, char** argv)
{
	Magick::InitializeMagick(argc > 0 ? argv[0] : nullptr);

	const std::string filename = "synfig-magickpp-zero-delay.gif";
	std::list<Magick::Image> frames;
	frames.emplace_back(Magick::Geometry(2, 2), Magick::Color("red"));
	frames.emplace_back(Magick::Geometry(2, 2), Magick::Color("blue"));
	for (auto& frame : frames)
		frame.animationDelay(0);
	Magick::writeImages(frames.begin(), frames.end(), filename);

	magickpp_mptr importer(synfig::FileSystem::Identifier(
		synfig::FileSystemNative::instance(), filename));
	ASSERT_FALSE(importer.is_animated());

	synfig::Surface surface;
	synfig::RendDesc renddesc;
	ASSERT(importer.get_frame(surface, renddesc, synfig::Time(0), nullptr));
	ASSERT_EQUAL(2, surface.get_w());
	ASSERT_EQUAL(2, surface.get_h());

	std::remove(filename.c_str());

	const std::string positive_filename = "synfig-magickpp-positive-delay.gif";
	std::list<Magick::Image> positive_frames;
	positive_frames.emplace_back(Magick::Geometry(2, 2), Magick::Color("red"));
	positive_frames.emplace_back(Magick::Geometry(2, 2), Magick::Color("blue"));
	for (auto& frame : positive_frames)
		frame.animationDelay(10);
	Magick::writeImages(positive_frames.begin(), positive_frames.end(), positive_filename);

	magickpp_mptr animated_importer(synfig::FileSystem::Identifier(
		synfig::FileSystemNative::instance(), positive_filename));
	ASSERT_TRUE(animated_importer.is_animated());

	// Keep the normal animation path covered as well as the zero-delay guard:
	// the importer must select the second frame at its boundary and wrap to the
	// first frame after one complete animation cycle.
	synfig::RendDesc positive_renddesc;
	synfig::Surface positive_surface;
	ASSERT(animated_importer.get_frame(positive_surface, positive_renddesc, synfig::Time(0), nullptr));
	ASSERT(positive_surface[0][0].get_r() > positive_surface[0][0].get_b());
	ASSERT(animated_importer.get_frame(positive_surface, positive_renddesc, synfig::Time(0.1), nullptr));
	ASSERT(positive_surface[0][0].get_b() > positive_surface[0][0].get_r());
	ASSERT(animated_importer.get_frame(positive_surface, positive_renddesc, synfig::Time(0.2), nullptr));
	ASSERT(positive_surface[0][0].get_r() > positive_surface[0][0].get_b());
	std::remove(positive_filename.c_str());
	return tst_exit_status;
}
