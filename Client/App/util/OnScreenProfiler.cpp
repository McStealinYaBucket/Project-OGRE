/* App/util/OnScreenProfiler.cpp -- October 2013. The drawing functions (DrawJobInfo and its neighbours,
   STUDIO 0x0087dca0-0x00882940) are not written. */

#include "stdafx.h"
#include "decomp.h"

#include "Util/OnScreenProfiler.h"
#include "Util/UIEvent.h"
#include "Util/Hash.h"
#include "rbx/atomic.h"

#include <windows.h>
#include <stdlib.h>
#include <string>

namespace RBX {

OnScreenProfiler* OnScreenProfiler::s_instance = NULL;

static G3D::Color4 s_baseColor_unk0x00eef744(0.0f, 0.0f, 0.0f, 0.8f);

static G3D::Color4 s_threadColors_unk0x00eef858[8] = {
	G3D::Color4(0.482f, 0.65f, 0.603f, 1.0f), G3D::Color4(0.96f, 0.843f, 0.6f, 1.0f),
	G3D::Color4(0.94f, 0.188f, 0.52f, 1.0f), G3D::Color4(0.63f, 0.41f, 0.749f, 1.0f),
	G3D::Color4(0.549f, 0.152f, 0.011f, 1.0f), G3D::Color4(0.78f, 0.16f, 0.478f, 1.0f),
	G3D::Color4(0.27f, 0.415f, 0.74f, 1.0f), G3D::Color4(0.768f, 0.65f, 0.188f, 1.0f) };

static G3D::Color4 s_jobColors_unk0x00eef8d8[11] = {
	G3D::Color4(0.29f, 0.5f, 0.588f, 1.0f), G3D::Color4(0.94f, 0.137f, 0.227f, 1.0f),
	G3D::Color4(0.89f, 0.73f, 0.48f, 1.0f), G3D::Color4(0.44f, 0.29f, 0.619f, 1.0f),
	G3D::Color4(0.631f, 0.45f, 0.254f, 1.0f), G3D::Color4(0.447f, 0.478f, 0.227f, 1.0f),
	G3D::Color4(0.27f, 0.415f, 0.74f, 1.0f), G3D::Color4(0.78f, 0.16f, 0.478f, 1.0f),
	G3D::Color4(0.78f, 0.46f, 0.192f, 1.0f), G3D::Color4(0.3f, 0.69f, 0.129f, 1.0f),
	G3D::Color4(0.78f, 0.85f, 0.643f, 1.0f) };

static inline const char* skipArbiterName(const char* name)
{
	for (const char* p = name; *p; ++p)
		if (*p == ':')
			return p + 1;
	return name;
}

// Not written: stand-in so the callers link.
void OnScreenProfiler::unk0x0087be50(int arg1, double* arg2)
{
	STUB(0x0087be50);
}

// STUB: PLAYER 0x0072f560
// STUB: STUDIO 0x0087ae80
void OSProfilerMarkerInfo::reset()
{
	m_name = NULL;
	m_bStarted = false;
	m_start = m_end = Time();
	m_threadID = 0;
	m_parent = 0;
	m_handle = 0;
	m_childTime = Time::Interval();
}

// FUNCTION: PLAYER 0x0072f680
// FUNCTION: STUDIO 0x0087afa0
OSProfilerRenderPerform* OnScreenProfiler::findRenderPerform_unk0x0087afa0(unsigned long long frameId)
{
	if (m_unk0x8 < _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE)
		return NULL;

	for (int i = 0; i < _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE; ++i)
		if (m_renderPerform[i].m_frameId == frameId)
			return &m_renderPerform[i];
	return NULL;
}

// STUB: PLAYER 0x0072f7b0
// STUB: STUDIO 0x0087b0d0
void OnScreenProfiler::setPaused_unk0x0087b0d0(bool paused)
{
	if (!paused)
	{
		m_cFrameInfoIdx = 0;
		OSProfilerFrameInfo* frame = getFrameInfo(0);
		memset(frame, 0, sizeof(OSProfilerFrameInfo));
		memset(frame->m_lastMarker, -1, sizeof(frame->m_lastMarker));
		m_unk0x12 = paused;
		m_paused = paused;
	}
	else
	{
		m_unk0x54 = m_cFrameInfoIdx;
		m_unk0x50 = m_cFrameInfoIdx;
		m_unk0x12 = false;
		m_paused = paused;
	}
}

// STUB: PLAYER 0x0072f810
// STUB: STUDIO 0x0087b130
OSProfilerThreadInfo* OnScreenProfiler::findThreadInfo_unk0x0087b130(long threadID)
{
	for (int i = 0; i < m_numOfThread; ++i)
		if (m_threadInfo[i].m_threadID == threadID)
			return &m_threadInfo[i];
	return NULL;
}

// STUB: PLAYER 0x0072f850
// STUB: STUDIO 0x0087b170
void OnScreenProfiler::getFrameJobTotals_unk0x0087b170(long frameIdx, long& callCount, long& startedCount)
{
	OSProfilerFrameInfo* frame = getFrameInfo(frameIdx);
	callCount = 0;
	startedCount = 0;
	for (int i = 0; i < m_numOfJobInfo; ++i)
	{
		callCount += frame->m_jobs[i].m_callCount;
		if (frame->m_jobs[i].m_flags & 1)
			++startedCount;
	}
}

// FUNCTION: PLAYER 0x0072f8a0
// FUNCTION: STUDIO 0x0087b1c0
float OSProfilerJobFrameInfo::getTotalDuration() const
{
	float total = 0.0f;
	for (int i = 0; i < m_callCount && i < _RBX_OSPROFILER_CALL_LIST_SIZE; ++i)
		total += m_duration[i];
	return total;
}

// STUB: PLAYER 0x0072f960
// STUB: STUDIO 0x0087b280
void OSProfilerFrameInfo::updateMaxTimes_unk0x0087b280()
{
	m_maxJobTime = 0.0f;
	for (int i = 0; i < OnScreenProfiler::GetInst()->m_getNumOfJobInfo(); ++i)
	{
		float total = m_jobs[i].getTotalDuration();
		if (total > m_maxJobTime)
			m_maxJobTime = total;
	}

	m_maxThreadTime = 0.0f;
	for (int i = 0; i < OnScreenProfiler::GetInst()->m_getNumOfThread(); ++i)
	{
		if (m_threads[i].m_totalTime > m_maxThreadTime)
			m_maxThreadTime = m_threads[i].m_totalTime;
	}
}

// FUNCTION: PLAYER 0x0072fa80
// FUNCTION: STUDIO 0x0087b3a0
long OSProfilerFrameInfo::getTotalRunout_unk0x0087b3a0() const
{
	long total = 0;
	for (int i = 0; i < _RBX_OSPROFILER_THREAD_LIST_SIZE; ++i)
		total += m_runoutMarkerCounter[i];
	return total;
}

// STUB: PLAYER 0x0072faf0
// STUB: STUDIO 0x0087b410
#line 376
OnScreenProfiler::~OnScreenProfiler()
{ RBXASSERT((s_instance != NULL) && "OnScreenProfiler has already been deleted");
	s_instance = NULL;
}

// STUB: PLAYER 0x0072fb50
// STUB: STUDIO 0x0087b470
OSProfilerJobInfo* OnScreenProfiler::findJobInfo_unk0x0087b470(TaskScheduler::Job* job)
{
	for (int i = 0; i < m_numOfJobInfo; ++i)
		if (m_jobs[i].m_job == job)
			return &m_jobs[i];
	return NULL;
}

// STUB: PLAYER 0x0072fb90
// STUB: STUDIO 0x0087b4b0
void OnScreenProfiler::onUIEvent_unk0x0087b4b0(const UIEvent& event)
{
	switch (event.eventType)
	{
	case UIEvent::KEY_UP:
		if (m_visible)
		{
			switch (event.key)
			{
			case SDLK_u:
				m_offsetY -= 5.0f;
				break;
			case SDLK_j:
				m_offsetY += 5.0f;
				break;
			case SDLK_k:
				m_offsetX += 5.0f;
				break;
			case SDLK_h:
				m_offsetX -= 5.0f;
				break;
			case SDLK_r:
				m_scale = 1.0f;
				m_offsetX = 0.0f;
				m_offsetY = 0.0f;
				break;
			case SDLK_END:
				m_unk0x5c = !m_unk0x5c;
				break;
			case SDLK_a:
				m_scale += 0.1f;
				break;
			case SDLK_z:
				m_scale -= 0.1f;
				if (m_scale < 0.0f)
					m_scale = 0.0f;
				break;
			case SDLK_PAGEUP:
				m_unk0x58 = m_unk0x58 + 1 >= 5 ? 0 : m_unk0x58 + 1;
				break;
			case SDLK_PAGEDOWN:
				m_unk0x58 = m_unk0x58 - 1 < 0 ? 4 : m_unk0x58 - 1;
				break;
			case SDLK_DELETE:
				m_unk0x12 = true;
				break;
			case SDLK_INSERT:
				m_unk0x18 = m_unk0x18 == 0.0f ? 1 : 0;
				break;
			case SDLK_RIGHT:
				if (m_paused)
					m_unk0x50 = m_unk0x50 + 1 >= _RBX_OSPROFILER_FRAME_CACHE_SIZE ? 0 : m_unk0x50 + 1;
				break;
			case SDLK_LEFT:
				if (m_paused)
					m_unk0x50 = m_unk0x50 - 1 < 0 ? _RBX_OSPROFILER_FRAME_CACHE_SIZE - 1 : m_unk0x50 - 1;
				break;
			}
		}
		break;
	case UIEvent::KEY_DOWN:
		if (event.key == SDLK_F7 && (event.mod & (KMOD_LSHIFT | KMOD_RSHIFT)))
			m_visible = !m_visible;
		break;
	}
}

// STUB: PLAYER 0x0072fe40
// STUB: STUDIO 0x0087b760
size_t OnScreenProfiler::ToHash(const char* text)
{
	return Hash::hash(std::string(text));
}

// STUB: PLAYER 0x0072feb0
// STUB: STUDIO 0x0087b7d0
G3D::Color4 OnScreenProfiler::getRandomColor_unk0x0087b7d0(const G3D::Color4* mix)
{
	float r = rand() * (1.0f / RAND_MAX);
	float g = rand() * (1.0f / RAND_MAX);
	float b = rand() * (1.0f / RAND_MAX);
	if (mix)
	{
		r += (mix->r - r) * -0.5f;
		g += (mix->g - g) * -0.5f;
		b += (mix->b - b) * -0.5f;
	}
	return G3D::Color4(r, g, b, 1.0f);
}

// FUNCTION: PLAYER 0x007301d0
// FUNCTION: STUDIO 0x0087baf0
long OnScreenProfiler::nextRenderPerform_unk0x0087baf0()
{
	if (++m_cRenderPerformDataIdx >= _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE)
		m_cRenderPerformDataIdx = 0;

	long idx = m_cRenderPerformDataIdx;
	OSProfilerRenderPerform* perform = getCurRenderPerform();
	perform->m_idx = idx;
	perform->m_unk0x8 = 0;
	perform->m_frameId = 0;
	perform->m_unk0x20 = false;
	return m_cRenderPerformDataIdx;
}

// STUB: PLAYER 0x00730220
// STUB: STUDIO 0x0087bb40
double OnScreenProfiler::getRenderPerformDelta_unk0x0087bb40(unsigned long long frameId)
{
	if (m_unk0x8 < _RBX_OSPROFILER_RENDER_PERFORM_CACHE_SIZE)
		return 0.0;

	OSProfilerRenderPerform* current = findRenderPerform_unk0x0087afa0(frameId);
	if (current)
	{
		OSProfilerRenderPerform* previous = &m_renderPerform[getPrevRenderPerformIdx(current->m_idx)];
		if (previous->m_unk0x8 <= current->m_unk0x8)
			return (current->m_unk0x18 - previous->m_unk0x18).seconds();
	}
	return 0.0;
}

// STUB: PLAYER 0x007302a0
// STUB: STUDIO 0x0087bbc0
bool OnScreenProfiler::IsPreAllocateJob(const char* name, long& jobIdx)
{
	static size_t renderHash = ToHash("Render");
	static size_t physicsHash = ToHash("Physics");
	static size_t renderRequestHash = ToHash("RenderRequest");

	size_t hash = ToHash(name);
	if (renderHash == hash)
	{
		jobIdx = 1;
		return true;
	}
	if (physicsHash == hash)
	{
		jobIdx = 0;
		return true;
	}
	if (renderRequestHash == hash)
	{
		jobIdx = 2;
		return true;
	}
	return false;
}

// STUB: PLAYER 0x007304b0
// STUB: STUDIO 0x0087bdd0
OSProfilerFrameInfo* OnScreenProfiler::advanceFrame_unk0x0087bdd0()
{
	OSProfilerFrameInfo* frame = getFrameInfo(m_cFrameInfoIdx + 1 >= _RBX_OSPROFILER_FRAME_CACHE_SIZE ? 0 : m_cFrameInfoIdx + 1);
	memset(frame, 0, sizeof(OSProfilerFrameInfo));
	memset(frame->m_lastMarker, -1, sizeof(frame->m_lastMarker));
	m_cFrameInfoIdx = m_cFrameInfoIdx + 1 >= _RBX_OSPROFILER_FRAME_CACHE_SIZE ? 0 : m_cFrameInfoIdx + 1;
	return frame;
}

// STUB: PLAYER 0x007306f0
// STUB: STUDIO 0x0087c010
#line 1798
long OnScreenProfiler::AllocateThreadInfo(long threadID)
{
	OSProfilerThreadInfo* threadInfo = findThreadInfo_unk0x0087b130(threadID);
	if (!threadInfo)
	{
		long newThreadInfoIdx = RbxInterlockedIncrement(&m_numOfThread) - 1;
#line 1805
		RBXASSERT((newThreadInfoIdx < _RBX_OSPROFILER_THREAD_LIST_SIZE) && (newThreadInfoIdx >= 0));
		OSProfilerThreadInfo& info = m_threadInfo[newThreadInfoIdx];
		info.m_threadID = threadID;
		info.m_threadInfoIdx = newThreadInfoIdx;
		GetInst();
		G3D::Color4 mix;
		info.m_color = newThreadInfoIdx < 8 ? s_threadColors_unk0x00eef858[newThreadInfoIdx]
			: getRandomColor_unk0x0087b7d0(&(mix = s_baseColor_unk0x00eef744));
		return newThreadInfoIdx;
	}
#line 1821
	RBXASSERT((threadInfo->m_threadInfoIdx < _RBX_OSPROFILER_THREAD_LIST_SIZE) && (threadInfo->m_threadInfoIdx >= 0));
	return threadInfo->m_threadInfoIdx;
}

// STUB: PLAYER 0x00730c20
// STUB: STUDIO 0x0087c540
#line 420
void OnScreenProfiler::UpdateJobEnd(TaskScheduler::Job* job)
{
	if (m_paused)
	{
		OSProfilerJobInfo* jobInfoSlot = findJobInfo_unk0x0087b470(job);
#line 431
		RBXASSERT((jobInfoSlot != NULL) && "Fail to find job slot when job end??");
		if (jobInfoSlot->m_jobIdx == 1 && hasInst())
		{
			double result;
			GetInst()->unk0x0087be50(2, &result);
		}
		return;
	}

	OSProfilerJobInfo* jobInfoSlot = findJobInfo_unk0x0087b470(job);
#line 448
	RBXASSERT((jobInfoSlot != NULL) && "Fail to find job slot when job end??");
	if (jobInfoSlot)
	{
		int frameIdx = m_cFrameInfoIdx;
		int previousIdx = frameIdx - 1 < 0 ? _RBX_OSPROFILER_FRAME_CACHE_SIZE - 1 : frameIdx - 1;
		Time now = Time::now<Time::Fast>();
		OSProfilerJobFrameInfo* jobFrameInfo = GetJobFrameInfo(jobInfoSlot, frameIdx);
		jobFrameInfo->m_end = now;

		if (!(jobFrameInfo->m_flags & 1))
		{
			OSProfilerJobFrameInfo* previous = GetJobFrameInfo(jobInfoSlot, previousIdx);
			if (!(previous->m_flags & 1))
				jobFrameInfo->m_start = now;
			else
			{
				previous->m_flags |= 4;
				previous->m_end = now;
				jobFrameInfo->m_start = previous->m_start;
				jobFrameInfo->m_end = previous->m_end;
				jobFrameInfo->m_flags |= 8;
			}
		}
		jobFrameInfo->m_flags &= ~1;

		if (jobFrameInfo->m_callCount < _RBX_OSPROFILER_CALL_LIST_SIZE)
		{
			jobFrameInfo->m_duration[jobFrameInfo->m_callCount] = (float)(jobFrameInfo->m_end - jobFrameInfo->m_start).seconds();
			jobFrameInfo->m_threadID[jobFrameInfo->m_callCount] = GetCurrentThreadId();
			jobFrameInfo->m_startTimes[jobFrameInfo->m_callCount] = jobFrameInfo->m_start;

			OSProfilerThreadFrameInfo* threadFrameInfo = getThreadFrameInfo(m_cFrameInfoIdx,
				AllocateThreadInfo(jobFrameInfo->m_threadID[jobFrameInfo->m_callCount]));
			threadFrameInfo->m_callCount += 1;
			threadFrameInfo->m_totalTime += jobFrameInfo->m_duration[jobFrameInfo->m_callCount];
		}
		else
			jobFrameInfo->m_flags |= 2;

		++jobFrameInfo->m_callCount;
#line 507
		RBXASSERT(jobFrameInfo->m_callCount > 0);

		if (jobInfoSlot->m_jobIdx == 1 && hasInst())
		{
			double result;
			GetInst()->unk0x0087be50(2, &result);
		}
	}
}

// STUB: PLAYER 0x00730ee0
// STUB: STUDIO 0x0087c800
void OnScreenProfiler::BeginMarker(const char* markerName)
{
	if (m_paused)
		return;

	OSProfilerFrameInfo* cFrameInfo = getFrameInfo(m_cFrameInfoIdx);
	long markerIdx = RbxInterlockedIncrement(&cFrameInfo->m_numOfMarker) - 1;
	if (markerIdx >= _RBX_OSPROFILER_MARKER_LIST_SIZE)
	{
		long threadIdx = AllocateThreadInfo(GetCurrentThreadId());
#line 616
		RBXASSERT((threadIdx < _RBX_OSPROFILER_THREAD_LIST_SIZE) && (threadIdx >= 0));
		++cFrameInfo->m_runoutMarkerCounter[threadIdx];
	}
	else
	{
		OSProfilerMarkerInfo& markerInfo = cFrameInfo->m_markers[markerIdx];
		markerInfo.reset();
#line 628
		RBXASSERT(markerName != NULL);
		markerInfo.m_name = markerName;
		markerInfo.m_threadID = GetCurrentThreadId();
		markerInfo.m_handle = markerIdx;
		long threadIdx = AllocateThreadInfo(markerInfo.m_threadID);
		markerInfo.m_parent = cFrameInfo->m_lastMarker[threadIdx];
		cFrameInfo->m_lastMarker[threadIdx] = markerIdx;
		markerInfo.m_start = Time::now<Time::Fast>();
		markerInfo.m_bStarted = true;
	}
}

// STUB: PLAYER 0x00731030
// STUB: STUDIO 0x0087c950
void OnScreenProfiler::EndMarker()
{
	if (m_paused)
		return;

	OSProfilerFrameInfo* cFrameInfo = getFrameInfo(m_cFrameInfoIdx);
	if (cFrameInfo->m_numOfMarker == 0)
		return;

	long threadIdx = AllocateThreadInfo(GetCurrentThreadId());
#line 663
	RBXASSERT((threadIdx < _RBX_OSPROFILER_THREAD_LIST_SIZE) && (threadIdx >= 0));
	if (cFrameInfo->m_runoutMarkerCounter[threadIdx] > 0)
	{
		--cFrameInfo->m_runoutMarkerCounter[threadIdx];
#line 669
		RBXASSERT(cFrameInfo->m_runoutMarkerCounter[threadIdx] >= 0);
		return;
	}

	int markerHandle = cFrameInfo->m_lastMarker[threadIdx];
#line 677
	RBXASSERT(!((cFrameInfo->m_numOfMarker == 0) && (markerHandle != -1)));
	if (markerHandle != -1)
	{
		OSProfilerMarkerInfo& markerInfo = cFrameInfo->m_markers[markerHandle];
#line 693
		RBXASSERT(markerInfo.m_threadID == GetCurrentThreadId());
		RBXASSERT((markerHandle >= 0) && (markerHandle < cFrameInfo->m_numOfMarker));
		RBXASSERT(markerInfo.m_bStarted);
		RBXASSERT(markerInfo.m_handle == markerHandle);

		markerInfo.m_end = Time::now<Time::Fast>();
		Time::Interval duration = markerInfo.m_end - markerInfo.m_start;
		markerInfo.m_bStarted = false;
		if (markerInfo.m_parent != -1)
		{
			OSProfilerMarkerInfo& parentMarkerInfo = cFrameInfo->m_markers[markerInfo.m_parent];
#line 713
			RBXASSERT(parentMarkerInfo.m_threadID == markerInfo.m_threadID);
			parentMarkerInfo.m_childTime += duration;
		}
		cFrameInfo->m_lastMarker[threadIdx] = markerInfo.m_parent;
	}
}

// STUB: PLAYER 0x00731c30
// STUB: STUDIO 0x0087d450
#line 340
OnScreenProfiler::OnScreenProfiler()
	: m_unk0x8(0)
	, m_paused(false)
	, m_visible(false)
	, m_unk0x12(false)
	, m_scale(1.0f)
	, m_unk0x18(0.0f)
	, m_numOfJobInfo(0)
	, m_cFrameInfoIdx(0)
	, m_unk0x58(0)
	, m_unk0x5c(false)
	, m_tooManyJobs(false)
	, m_numOfThread(0)
{
#line 346
	RBXASSERT((s_instance == NULL) && "OnScreenProfiler has already been created");
	s_instance = this;
	m_offsetX = 0.0f;
	m_offsetY = 0.0f;
	m_cRenderPerformDataIdx = 0;

	OSProfilerRenderPerform* perform = getCurRenderPerform();
	perform->m_unk0x8 = 0;
	perform->m_frameId = 0;
	perform->m_idx = 0;
	perform->m_unk0x20 = false;

	for (int i = 0; i < 3; ++i)
		m_jobs[i].reset();
}

// STUB: PLAYER 0x00731d80
// STUB: STUDIO 0x0087d5a0
OSProfilerJobInfo* OnScreenProfiler::AllocateNewJobInfo(TaskScheduler::Job* job)
{
	if (m_numOfJobInfo >= _RBX_OSPROFILER_JOB_LIST_SIZE)
	{
		m_tooManyJobs = true;
		return NULL;
	}

	long jobIdx;
	if (!IsPreAllocateJob(skipArbiterName(job->getDebugName().c_str()), jobIdx))
		jobIdx = RbxInterlockedIncrement(&m_numOfJobInfo) - 1;

	OSProfilerJobInfo& jobInfo = m_jobs[jobIdx];
	jobInfo.reset();
	jobInfo.m_job = job;
	if (job->getDebugName().size() > 1)
		strncpy(jobInfo.m_name, skipArbiterName(job->getDebugName().c_str()), sizeof(jobInfo.m_name));

	GetInst();
	G3D::Color4 mix;
	jobInfo.m_color = jobIdx < 11 ? s_jobColors_unk0x00eef8d8[jobIdx]
		: getRandomColor_unk0x0087b7d0(&(mix = s_baseColor_unk0x00eef744));
	jobInfo.m_jobIdx = jobIdx;

	OSProfilerJobFrameInfo* jobFrameInfo = GetJobFrameInfo(&jobInfo, m_cFrameInfoIdx);
	jobFrameInfo->m_flags &= ~0xf;
	jobFrameInfo->m_callCount = 0;
	return &jobInfo;
}

// STUB: PLAYER 0x00733a90
// STUB: STUDIO 0x0087f2b0
void OnScreenProfiler::UpdateJobStart(TaskScheduler::Job* job)
{
	OSProfilerJobInfo* jobInfo = findJobInfo_unk0x0087b470(job);
	if (!jobInfo)
		jobInfo = AllocateNewJobInfo(job);

	if (!m_paused && jobInfo)
	{
		int frameIdx = m_cFrameInfoIdx;
		Time now = Time::now<Time::Fast>();
		OSProfilerJobFrameInfo* jobFrameInfo = GetJobFrameInfo(jobInfo, frameIdx);
		jobFrameInfo->m_start = now;
		jobFrameInfo->m_flags |= 1;
	}
}

} // namespace RBX
