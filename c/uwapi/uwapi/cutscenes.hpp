#ifndef unnatural_uwapi_cutscenes_hpp_sr5dtzhfk
#define unnatural_uwapi_cutscenes_hpp_sr5dtzhfk

#include <memory>

#include "scripts.hpp"

namespace uw
{
	struct CutsceneBase
	{
		CutsceneBase() { uwCutsceneBegin(); }

		virtual ~CutsceneBase()
		{
			switch (uwGameState())
			{
				case UwGameStateEnum_CutscenePaused:
				case UwGameStateEnum_CutsceneRunning:
				{
					uwCutsceneEnd();
					break;
				}
				default:
					break;
			}
		}

		virtual float perform() { return 1; }

		virtual void update()
		{
			const float current = uwCutsceneTime();
			if (current >= time)
			{
				const float duration = perform();
				time = current + duration;
				step++;
			}
		}

		virtual void cancel() { uwCutsceneEnd(); }

		uint32 step = 0;
		float time = 0; // seconds
	};

	std::unique_ptr<CutsceneBase> cutscene;

	void updateCutscene()
	{
		switch (uwGameState())
		{
			case UwGameStateEnum_CutscenePaused:
			case UwGameStateEnum_CutsceneRunning:
			{
				if (cutscene)
					cutscene->update();
				break;
			}
			default:
			{
				cutscene.release();
				break;
			}
		}
	}
}

extern "C" void uwCutsceneSkipCallback(void)
{
	using namespace uw;
	if (cutscene)
	{
		cutscene->cancel();
		cutscene.release();
	}
}

#endif // unnatural_uwapi_cutscenes_hpp_sr5dtzhfk
