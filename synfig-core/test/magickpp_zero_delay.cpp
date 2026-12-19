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
	return tst_exit_status;
}
