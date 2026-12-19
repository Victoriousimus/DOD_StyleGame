#pragma once
#ifndef MY_LIB_ONLINE_LOGICS_REALISATION
#define MY_LIB_ONLINE_LOGICS_REALISATION
#define Curs emg::Data.Logic.online_manager_list_
#define Queue emg::Data.Logic.queue_add_to_draw_
#define ToDraw(eIndexToDraw) emg::render::InsertInDrawPipeline(eIndexToDraw);
#define ToHide(eIndexToDraw) emg::render::RemoveInDrawPipeline(eIndexToDraw);

enum WAYMASK {
	X = gmth::SInstnOffSet::WAYMASK::X,
	Y = gmth::SInstnOffSet::WAYMASK::Y,
	Z = gmth::SInstnOffSet::WAYMASK::Z
};
__forceinline Bool online_process(i_2b& _indx) {
	return _indx > ENTITY_LIMIT;
}

__forceinline void emg::logics::LocalManagerTic() {
	i_2b enty_indx = 0;
	Bool hide_flag = 0;
	Curs.First();
	while ((enty_indx = Queue.Pop()) >= 0) {
		ToDraw(enty_indx);
		Curs.PushItem(enty_indx);
	}
	while ((enty_indx = Curs.DataItem()) > 0){
		Bool hide_flag = online_process(enty_indx);
		if (hide_flag) {
			ToHide(enty_indx);
			Curs.RemoveItem();
		} else {
			if (Curs.NextItem() < 0) break;;
		}
	}
}
#undef Curs
#undef Queue
#undef ToDraw
#undef ToHide

#endif // MY_LIB_OFFLINE_LOGICS_REALISATION