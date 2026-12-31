/* Util/OnScreenProfiler.h -- October 2013. Class and method names are the iOS symbols; the layout is read
   from the STUDIO bodies at 0x0087ae80-0x0087f320. Members with no evidence for a name are m_unk0xNN.
   The header path and the line numbers of its asserts are the ones the 2013 strings record. */

#pragma once

#include <string.h>

#include <G3D/Color4.h>

#include "rbx/Debug.h"
#include "rbx/rbxtime.h"
#include "rbx/TaskScheduler.Job.h"

#define _RBX_OSPROFILER_FRAME_CACHE_SIZE 60
#define _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE 60
#define _RBX_OSPROFILER_THREAD_LIST_SIZE 16
#define _RBX_OSPROFILER_JOB_LIST_SIZE 32
#define _RBX_OSPROFILER_MARKER_LIST_SIZE 256
#define _RBX_OSPROFILER_CALL_LIST_SIZE 10

namespace RBX
{
	class UIEvent;

	// 0x30 bytes.
	struct OSProfilerMarkerInfo
	{
		const char* m_name;		// 0x00
		long m_threadID;		// 0x04
		Time m_start;			// 0x08
		Time m_end;				// 0x10
		bool m_bStarted;		// 0x18
		int m_parent;			// 0x1c
		Time::Interval m_childTime;	// 0x20
		int m_handle;			// 0x28

		void reset();
	};

	// One job's calls within one frame, 0xb8 bytes.
	struct OSProfilerJobFrameInfo
	{
		Time m_start;			// 0x00
		Time m_end;				// 0x08
		long m_threadID[_RBX_OSPROFILER_CALL_LIST_SIZE];	// 0x10
		float m_duration[_RBX_OSPROFILER_CALL_LIST_SIZE];	// 0x38
		Time m_startTimes[_RBX_OSPROFILER_CALL_LIST_SIZE];	// 0x60
		long m_callCount;		// 0xb0
		unsigned int m_flags;	// 0xb4: 1 started, 2 too many calls, 4 ran into the next frame, 8 ran from the last one

		float getTotalDuration() const;
	};

	struct OSProfilerThreadFrameInfo
	{
		float m_totalTime;		// 0x00
		long m_callCount;		// 0x04
	};

	// 0x4838 bytes.
	struct OSProfilerFrameInfo
	{
		int m_unk0x0;
		Time m_unk0x8;
		Time m_unk0x10;
		Time m_unk0x18;
		Time m_unk0x20;
		float m_maxThreadTime;	// 0x28
		float m_maxJobTime;		// 0x2c
		long m_numOfMarker;		// 0x30
		int m_lastMarker[_RBX_OSPROFILER_THREAD_LIST_SIZE];	// 0x34
		OSProfilerMarkerInfo m_markers[_RBX_OSPROFILER_MARKER_LIST_SIZE];	// 0x78
		long m_runoutMarkerCounter[_RBX_OSPROFILER_THREAD_LIST_SIZE];		// 0x3078
		OSProfilerJobFrameInfo m_jobs[_RBX_OSPROFILER_JOB_LIST_SIZE];		// 0x30b8
		OSProfilerThreadFrameInfo m_threads[_RBX_OSPROFILER_THREAD_LIST_SIZE];	// 0x47b8

		void updateMaxTimes_unk0x0087b280();
		long getTotalRunout_unk0x0087b3a0() const;
	};

	// 0x98 bytes.
	struct OSProfilerJobInfo
	{
		char m_name[0x80];				// 0x00
		TaskScheduler::Job* m_job;		// 0x80
		long m_jobIdx;					// 0x84
		G3D::Color4 m_color;			// 0x88

		void reset()
		{
			m_job = NULL;
			m_jobIdx = -1;
			m_name[0] = 0;
		}
	};

	struct OSProfilerThreadInfo
	{
		long m_threadID;		// 0x00
		long m_threadInfoIdx;	// 0x04
		G3D::Color4 m_color;	// 0x08
	};

	// 0x28 bytes.
	struct OSProfilerRenderPerform
	{
		unsigned long long m_frameId;	// 0x00
		unsigned long long m_unk0x8;
		Time m_unk0x10;
		Time m_unk0x18;
		bool m_unk0x20;
		long m_idx;						// 0x24
	};

	struct OSProfilerUnk0x111770
	{
		long m_unk0x0;
		Time m_unk0x8;
		Time m_unk0x10;
	};

	class OnScreenProfiler
	{
	public:
		OnScreenProfiler();
		virtual ~OnScreenProfiler();

		static OnScreenProfiler* GetInst()
		{
#line 267
			RBXASSERT(s_instance && "OnScreenProfiler not created yet!");
			return s_instance;
		}

		static bool hasInst() { return s_instance != NULL; }

		void onUIEvent_unk0x0087b4b0(const UIEvent& event);
		void setPaused_unk0x0087b0d0(bool paused);

		size_t ToHash(const char* text);
		bool IsPreAllocateJob(const char* name, long& jobIdx);

		// FUNCTION: PLAYER 0x0072f5b0
		// FUNCTION: STUDIO 0x0087aed0
		OSProfilerRenderPerform* getCurRenderPerform()
		{
#line 498
			RBXASSERT(((m_cRenderPerformDataIdx >= 0) && (m_cRenderPerformDataIdx < _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE)) && "Invalid render perform data index!");
			return &m_renderPerform[m_cRenderPerformDataIdx];
		}

		// STUB: PLAYER 0x0072f620
		// STUB: STUDIO 0x0087af40
		__declspec(noinline) long getPrevRenderPerformIdx(long cRenderPerformDataIdx)
		{
#line 509
			RBXASSERT((cRenderPerformDataIdx >= 0) && (cRenderPerformDataIdx < _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE) && "Invalid render perform data index pass in!");
			long prev = cRenderPerformDataIdx - 1;
			return prev < 0 ? _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE - 1 : prev;
		}

		// STUB: PLAYER 0x007303e0
		// STUB: STUDIO 0x0087bd00
		__declspec(noinline) OSProfilerJobFrameInfo* GetJobFrameInfo(OSProfilerJobInfo* jobInfo, int frameIdx)
		{
#line 613
			RBXASSERT((jobInfo != NULL) && "Invalid jobinfo");
			RBXASSERT(((jobInfo->m_jobIdx < m_numOfJobInfo) && (jobInfo->m_jobIdx >= 0)));
			return &getFrameInfo(frameIdx)->m_jobs[jobInfo->m_jobIdx];
		}

		// FUNCTION: PLAYER 0x0072f6e0
		// FUNCTION: STUDIO 0x0087b000
		__declspec(noinline) OSProfilerFrameInfo* getFrameInfo(long frameInfoIdx)
		{
#line 624
			RBXASSERT(((frameInfoIdx < _RBX_OSPROFILER_FRAME_CACHE_SIZE) && (frameInfoIdx >= 0)));
			return &m_frames[frameInfoIdx];
		}

		// STUB: PLAYER 0x0072f740
		// STUB: STUDIO 0x0087b060
		__declspec(noinline) OSProfilerThreadFrameInfo* getThreadFrameInfo(long frameInfoIdx, long threadInfoIdx)
		{
#line 653
			RBXASSERT(((threadInfoIdx < m_numOfThread) && (threadInfoIdx >= 0)));
			return &getFrameInfo(frameInfoIdx)->m_threads[threadInfoIdx];
		}

		__declspec(noinline) OSProfilerRenderPerform* findRenderPerform_unk0x0087afa0(unsigned long long frameId);
		double getRenderPerformDelta_unk0x0087bb40(unsigned long long frameId);
		long nextRenderPerform_unk0x0087baf0();

		__declspec(noinline) OSProfilerThreadInfo* findThreadInfo_unk0x0087b130(long threadID);
		long AllocateThreadInfo(long threadID);
		__declspec(noinline) OSProfilerJobInfo* findJobInfo_unk0x0087b470(TaskScheduler::Job* job);
		OSProfilerJobInfo* AllocateNewJobInfo(TaskScheduler::Job* job);
		void getFrameJobTotals_unk0x0087b170(long frameIdx, long& callCount, long& startedCount);
		G3D::Color4 getRandomColor_unk0x0087b7d0(const G3D::Color4* mix);
		OSProfilerFrameInfo* advanceFrame_unk0x0087bdd0();
		void unk0x0087be50(int arg1, double* arg2);

		void UpdateJobStart(TaskScheduler::Job* job);
		void UpdateJobEnd(TaskScheduler::Job* job);
		void BeginMarker(const char* markerName);
		void EndMarker();

		long m_getNumOfJobInfo() const { return m_numOfJobInfo; }
		long m_getNumOfThread() const { return m_numOfThread; }

	private:
		unsigned long long m_unk0x8;		// frames so far
		bool m_paused;						// 0x10
		bool m_visible;						// 0x11
		bool m_unk0x12;
		float m_scale;						// 0x14
		float m_unk0x18;
		long m_numOfJobInfo;				// 0x1c
		long m_cFrameInfoIdx;				// 0x20
		long m_unk0x24;
		float m_unk0x28;
		float m_unk0x2c;
		float m_offsetX;					// 0x30
		float m_offsetY;					// 0x34
		Time m_unk0x38;
		Time m_unk0x40;
		Time m_unk0x48;
		long m_unk0x50;
		long m_unk0x54;
		long m_unk0x58;
		bool m_unk0x5c;
		bool m_tooManyJobs;					// 0x5d
		OSProfilerFrameInfo m_frames[_RBX_OSPROFILER_FRAME_CACHE_SIZE];		// 0x60
		OSProfilerJobInfo m_jobs[_RBX_OSPROFILER_JOB_LIST_SIZE];			// 0x10ed80
		OSProfilerThreadInfo m_threadInfo[_RBX_OSPROFILER_THREAD_LIST_SIZE];	// 0x110080
		long m_numOfThread;					// 0x110200
		OSProfilerRenderPerform m_renderPerform[_RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE];	// 0x110208
		long m_cRenderPerformDataIdx;		// 0x110b68
		char m_unk0x110b6c[0x111770 - 0x110b6c];
		OSProfilerUnk0x111770 m_unk0x111770[256];

		static OnScreenProfiler* s_instance;	// STUDIO 0x00f91334
	};
} // namespace RBX
