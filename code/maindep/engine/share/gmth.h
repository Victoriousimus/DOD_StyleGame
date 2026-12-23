#pragma once
#ifndef _EMG_MATH_ATTACH_
#define _EMG_MATH_ATTACH_

//USE CODE:
//	github.com/deftio/qf_math

#define METER_TO_FLOAT 0.000247f
#define GMTH_PI 3.1415926f	
#define GMTH_ANGLE_R 0.0174532f
#define GMTH_ANGLE_A 57.295779f
#define GMTH_RADIANS 6.2831853f
#define GMTH_MIN_ANG_Y -1.57075f
#define GMTH_MAX_ANG_Y  1.57075f

typedef void* PMem;
typedef const char* c_wrd;
typedef char* t_wrd;
typedef const char c_sym;
typedef char t_sym;
typedef GLboolean Bool;
typedef GLfloat f_4b;
typedef GLdouble f_8b;
typedef int8_t i_1b;
typedef uint8_t u_1b;
typedef int16_t i_2b;
typedef uint16_t u_2b;
typedef int32_t i_4b;
typedef uint32_t u_4b;
typedef int64_t i_8b;
typedef uint64_t u_8b;
typedef glm::vec2 v2_8b;
typedef glm::vec3 v3_12b;
typedef glm::vec4 v4_16b;
typedef glm::mat4 m4_64b;

#define GMTH_ANG360(ang) static_cast<i_4b>((ang)) % 360) + ((ang) - static_cast<i_4b>((ang))
#define GMTH_ANGRAD(ang) static_cast<f_4b>(static_cast<i_4b>((ang)*10000000 ) % 62831853)/10000000.0f
#define GMTH_ADDRAD(ang) (ang) += ((ang) < 0 ? SPT_RADIANS : ((ang) >= SPT_RADIANS ? -SPT_RADIANS : 0.01f));

namespace gmth {
	struct U2_2pos {
		u_2b x;
		u_2b y;
	};
	struct F4_3pos {
		f_4b x;
		f_4b y;
		f_4b z;
	};
	struct F4_2pos {
		f_4b x;
		f_4b y;
	};
	struct SDrawOffsets {
		f_4b x;
		f_4b y;
	};
	struct F8_2pos {
		f_8b x;
		f_8b y;
	};
	struct MapVertex {
		f_4b x;
		f_4b y;
		f_4b u;
		f_4b v;
	};
	struct SEssenceMeta {
		i_2b txtr_id;
		i_2b anim_id;
		i_2b mesh_id;
		i_2b inst_id;
	};
	struct SLoadingShaders {
		u_4b mesh_VertShader;
		u_4b mesh_FragShader;
		u_4b region_VertShader;
		u_4b region_FragShader;
		u_4b compute_Shader;
		i_4b success_loading;
	};
	struct SInstnOffSet {
		enum WAYMASK : u_4b {
			X = 0b00000000000000000000001111111111u,
			Y = 0b00000000000011111111110000000000u,
			Z = 0b00111111111100000000000000000000u
		};
		f_4b VeloPos;
		f_4b VeloRot;
		u_4b VectorPos;
		u_4b VectorRot;
		void GetVelosityPos(F4_3pos* resultPos) {
			resultPos->x = (VectorPos & WAYMASK::X) > 0? VeloPos : 0.0f;
			resultPos->y = (VectorPos & WAYMASK::Y) > 0? VeloPos : 0.0f;
			resultPos->z = (VectorPos & WAYMASK::Z) > 0? VeloPos : 0.0f;
		}
		void GetVelosityRot(F4_3pos* resultRot) {
			resultRot->x = (VectorRot & WAYMASK::X) > 0 ? VeloRot : 0.0f;
			resultRot->y = (VectorRot & WAYMASK::Y) > 0 ? VeloRot : 0.0f;
			resultRot->z = (VectorRot & WAYMASK::Z) > 0 ? VeloRot : 0.0f;
		}
	};
	struct SInstnAttrib {
		f_4b pich;
		f_4b yaw;
		f_4b roll;
		f_4b x;
		f_4b z;	//}{0ba
		f_4b y;	//}{0ba
		i_4b ID_Material;
		i_4b ID_Instance;
	};
	struct SDrawCommand {
		u_4b vert_count;
		u_4b inst_count;
		u_4b vert_first;
		u_4b inst_first;
	};

#ifdef GMTH_FAST_SIN_COS
	#define GMTH_SIN_TABLE_SIZE 513u
	#define GMTH_FRAC_SCALE 0.00006103515625f
	#define GMTH_FRAC_PHASE 1335088.4288f
	#define GMTH_UCOS_PHASE 2097152u
	#define GMTH_PHAS_MASK 16777215u
	#define GMTH_FRAC_MASK 16383u
	namespace { //GMTH_FAST_SIN_COS
		static const f_4b SinTable[GMTH_SIN_TABLE_SIZE] = {
			0.00000000f,    0.01227154f,    0.02454123f,    0.03680722f,    0.04906767f,    0.06132074f,    0.07356456f,    0.08579731f,
			0.09801714f,    0.11022221f,    0.12241068f,    0.13458071f,    0.14673047f,    0.15885814f,    0.17096189f,    0.18303989f,
			0.19509032f,    0.20711138f,    0.21910124f,    0.23105811f,    0.24298018f,    0.25486566f,    0.26671276f,    0.27851969f,
			0.29028468f,    0.30200595f,    0.31368174f,    0.32531029f,    0.33688985f,    0.34841868f,    0.35989504f,    0.37131719f,
			0.38268343f,    0.39399204f,    0.40524131f,    0.41642956f,    0.42755509f,    0.43861624f,    0.44961133f,    0.46053871f,
			0.47139674f,    0.48218377f,    0.49289819f,    0.50353838f,    0.51410274f,    0.52458968f,    0.53499762f,    0.54532499f,
			0.55557023f,    0.56573181f,    0.57580819f,    0.58579786f,    0.59569930f,    0.60551104f,    0.61523159f,    0.62485949f,
			0.63439328f,    0.64383154f,    0.65317284f,    0.66241578f,    0.67155895f,    0.68060100f,    0.68954054f,    0.69837625f,
			0.70710678f,    0.71573083f,    0.72424708f,    0.73265427f,    0.74095113f,    0.74913639f,    0.75720885f,    0.76516727f,
			0.77301045f,    0.78073723f,    0.78834643f,    0.79583690f,    0.80320753f,    0.81045720f,    0.81758481f,    0.82458930f,
			0.83146961f,    0.83822471f,    0.84485357f,    0.85135519f,    0.85772861f,    0.86397286f,    0.87008699f,    0.87607009f,
			0.88192126f,    0.88763962f,    0.89322430f,    0.89867447f,    0.90398929f,    0.90916798f,    0.91420976f,    0.91911385f,
			0.92387953f,    0.92850608f,    0.93299280f,    0.93733901f,    0.94154407f,    0.94560733f,    0.94952818f,    0.95330604f,
			0.95694034f,    0.96043052f,    0.96377607f,    0.96697647f,    0.97003125f,    0.97293995f,    0.97570213f,    0.97831737f,
			0.98078528f,    0.98310549f,    0.98527764f,    0.98730142f,    0.98917651f,    0.99090264f,    0.99247953f,    0.99390697f,
			0.99518473f,    0.99631261f,    0.99729046f,    0.99811811f,    0.99879546f,    0.99932238f,    0.99969882f,    0.99992470f,
			1.00000000f,    0.99992470f,    0.99969882f,    0.99932238f,    0.99879546f,    0.99811811f,    0.99729046f,    0.99631261f,
			0.99518473f,    0.99390697f,    0.99247953f,    0.99090264f,    0.98917651f,    0.98730142f,    0.98527764f,    0.98310549f,
			0.98078528f,    0.97831737f,    0.97570213f,    0.97293995f,    0.97003125f,    0.96697647f,    0.96377607f,    0.96043052f,
			0.95694034f,    0.95330604f,    0.94952818f,    0.94560733f,    0.94154407f,    0.93733901f,    0.93299280f,    0.92850608f,
			0.92387953f,    0.91911385f,    0.91420976f,    0.90916798f,    0.90398929f,    0.89867447f,    0.89322430f,    0.88763962f,
			0.88192126f,    0.87607009f,    0.87008699f,    0.86397286f,    0.85772861f,    0.85135519f,    0.84485357f,    0.83822471f,
			0.83146961f,    0.82458930f,    0.81758481f,    0.81045720f,    0.80320753f,    0.79583690f,    0.78834643f,    0.78073723f,
			0.77301045f,    0.76516727f,    0.75720885f,    0.74913639f,    0.74095113f,    0.73265427f,    0.72424708f,    0.71573083f,
			0.70710678f,    0.69837625f,    0.68954054f,    0.68060100f,    0.67155895f,    0.66241578f,    0.65317284f,    0.64383154f,
			0.63439328f,    0.62485949f,    0.61523159f,    0.60551104f,    0.59569930f,    0.58579786f,    0.57580819f,    0.56573181f,
			0.55557023f,    0.54532499f,    0.53499762f,    0.52458968f,    0.51410274f,    0.50353838f,    0.49289819f,    0.48218377f,
			0.47139674f,    0.46053871f,    0.44961133f,    0.43861624f,    0.42755509f,    0.41642956f,    0.40524131f,    0.39399204f,
			0.38268343f,    0.37131719f,    0.35989504f,    0.34841868f,    0.33688985f,    0.32531029f,    0.31368174f,    0.30200595f,
			0.29028468f,    0.27851969f,    0.26671276f,    0.25486566f,    0.24298018f,    0.23105811f,    0.21910124f,    0.20711138f,
			0.19509032f,    0.18303989f,    0.17096189f,    0.15885814f,    0.14673047f,    0.13458071f,    0.12241068f,    0.11022221f,
			0.09801714f,    0.08579731f,    0.07356456f,    0.06132074f,    0.04906767f,    0.03680722f,    0.02454123f,    0.01227154f,
			0.00000000f,    -0.01227154f,    -0.02454123f,    -0.03680722f,    -0.04906767f,    -0.06132074f,    -0.07356456f,    -0.08579731f,
			-0.09801714f,    -0.11022221f,    -0.12241068f,    -0.13458071f,    -0.14673047f,    -0.15885814f,    -0.17096189f,    -0.18303989f,
			-0.19509032f,    -0.20711138f,    -0.21910124f,    -0.23105811f,    -0.24298018f,    -0.25486566f,    -0.26671276f,    -0.27851969f,
			-0.29028468f,    -0.30200595f,    -0.31368174f,    -0.32531029f,    -0.33688985f,    -0.34841868f,    -0.35989504f,    -0.37131719f,
			-0.38268343f,    -0.39399204f,    -0.40524131f,    -0.41642956f,    -0.42755509f,    -0.43861624f,    -0.44961133f,    -0.46053871f,
			-0.47139674f,    -0.48218377f,    -0.49289819f,    -0.50353838f,    -0.51410274f,    -0.52458968f,    -0.53499762f,    -0.54532499f,
			-0.55557023f,    -0.56573181f,    -0.57580819f,    -0.58579786f,    -0.59569930f,    -0.60551104f,    -0.61523159f,    -0.62485949f,
			-0.63439328f,    -0.64383154f,    -0.65317284f,    -0.66241578f,    -0.67155895f,    -0.68060100f,    -0.68954054f,    -0.69837625f,
			-0.70710678f,    -0.71573083f,    -0.72424708f,    -0.73265427f,    -0.74095113f,    -0.74913639f,    -0.75720885f,    -0.76516727f,
			-0.77301045f,    -0.78073723f,    -0.78834643f,    -0.79583690f,    -0.80320753f,    -0.81045720f,    -0.81758481f,    -0.82458930f,
			-0.83146961f,    -0.83822471f,    -0.84485357f,    -0.85135519f,    -0.85772861f,    -0.86397286f,    -0.87008699f,    -0.87607009f,
			-0.88192126f,    -0.88763962f,    -0.89322430f,    -0.89867447f,    -0.90398929f,    -0.90916798f,    -0.91420976f,    -0.91911385f,
			-0.92387953f,    -0.92850608f,    -0.93299280f,    -0.93733901f,    -0.94154407f,    -0.94560733f,    -0.94952818f,    -0.95330604f,
			-0.95694034f,    -0.96043052f,    -0.96377607f,    -0.96697647f,    -0.97003125f,    -0.97293995f,    -0.97570213f,    -0.97831737f,
			-0.98078528f,    -0.98310549f,    -0.98527764f,    -0.98730142f,    -0.98917651f,    -0.99090264f,    -0.99247953f,    -0.99390697f,
			-0.99518473f,    -0.99631261f,    -0.99729046f,    -0.99811811f,    -0.99879546f,    -0.99932238f,    -0.99969882f,    -0.99992470f,
			-1.00000000f,    -0.99992470f,    -0.99969882f,    -0.99932238f,    -0.99879546f,    -0.99811811f,    -0.99729046f,    -0.99631261f,
			-0.99518473f,    -0.99390697f,    -0.99247953f,    -0.99090264f,    -0.98917651f,    -0.98730142f,    -0.98527764f,    -0.98310549f,
			-0.98078528f,    -0.97831737f,    -0.97570213f,    -0.97293995f,    -0.97003125f,    -0.96697647f,    -0.96377607f,    -0.96043052f,
			-0.95694034f,    -0.95330604f,    -0.94952818f,    -0.94560733f,    -0.94154407f,    -0.93733901f,    -0.93299280f,    -0.92850608f,
			-0.92387953f,    -0.91911385f,    -0.91420976f,    -0.90916798f,    -0.90398929f,    -0.89867447f,    -0.89322430f,    -0.88763962f,
			-0.88192126f,    -0.87607009f,    -0.87008699f,    -0.86397286f,    -0.85772861f,    -0.85135519f,    -0.84485357f,    -0.83822471f,
			-0.83146961f,    -0.82458930f,    -0.81758481f,    -0.81045720f,    -0.80320753f,    -0.79583690f,    -0.78834643f,    -0.78073723f,
			-0.77301045f,    -0.76516727f,    -0.75720885f,    -0.74913639f,    -0.74095113f,    -0.73265427f,    -0.72424708f,    -0.71573083f,
			-0.70710678f,    -0.69837625f,    -0.68954054f,    -0.68060100f,    -0.67155895f,    -0.66241578f,    -0.65317284f,    -0.64383154f,
			-0.63439328f,    -0.62485949f,    -0.61523159f,    -0.60551104f,    -0.59569930f,    -0.58579786f,    -0.57580819f,    -0.56573181f,
			-0.55557023f,    -0.54532499f,    -0.53499762f,    -0.52458968f,    -0.51410274f,    -0.50353838f,    -0.49289819f,    -0.48218377f,
			-0.47139674f,    -0.46053871f,    -0.44961133f,    -0.43861624f,    -0.42755509f,    -0.41642956f,    -0.40524131f,    -0.39399204f,
			-0.38268343f,    -0.37131719f,    -0.35989504f,    -0.34841868f,    -0.33688985f,    -0.32531029f,    -0.31368174f,    -0.30200595f,
			-0.29028468f,    -0.27851969f,    -0.26671276f,    -0.25486566f,    -0.24298018f,    -0.23105811f,    -0.21910124f,    -0.20711138f,
			-0.19509032f,    -0.18303989f,    -0.17096189f,    -0.15885814f,    -0.14673047f,    -0.13458071f,    -0.12241068f,    -0.11022221f,
			-0.09801714f,    -0.08579731f,    -0.07356456f,    -0.06132074f,    -0.04906767f,    -0.03680722f,    -0.02454123f,    -0.01227154f,
			0.00000000f
		};
	};
	#define GMTH_SINTABLE_PROC(proc_result_, angle_phase_)	{													\
			(angle_phase_) = (angle_phase_) & GMTH_PHAS_MASK;													\
			u_4b sin_table_indx_ = ( (angle_phase_) >> 14 ) & 511;												\
			const f_4b& f_table_low_  = SinTable[sin_table_indx_];												\
			const f_4b& f_table_high_ = SinTable[++sin_table_indx_];											\
			const f_4b f_phase_frac_ = static_cast<f_4b>( (angle_phase_) & GMTH_FRAC_MASK );					\
			(proc_result_) = f_table_low_ + (f_table_high_ - f_table_low_) * (f_phase_frac_ * GMTH_FRAC_SCALE);	\
		}
	f_4b sin(f_4b radians) {
		f_4b result;
		u_4b angle_phase = static_cast<u_4b>(static_cast<i_4b>(radians * GMTH_FRAC_PHASE));
		GMTH_SINTABLE_PROC(result, angle_phase);
		return result;
	}
	f_4b cos(f_4b radians) {
		f_4b result;
		u_4b angle_phase = static_cast<u_4b>(static_cast<i_4b>(radians * GMTH_FRAC_PHASE)) + GMTH_UCOS_PHASE;
		GMTH_SINTABLE_PROC(result, angle_phase);
		return result;
	}
	#undef GMTH_SIN_TABLE_SIZE
	#undef GMTH_SINTABLE_PROC
	#undef GMTH_FRAC_MASK
	#undef GMTH_PHAS_MASK
	#undef GMTH_UCOS_PHASE
	#undef GMTH_FRAC_PHASE
	#undef GMTH_FRAC_SCALE
#endif

#ifdef GMTH_ARR_QUEUE
	struct SI2b_ArrQueue {
	private:
		i_2b arr[GMTH_ARR_QUEUE];
		u_2b inp;
		u_2b out;
		u_2b lim;
	public:
		SI2b_ArrQueue() : inp(0), out(0), arr(0), lim(GMTH_ARR_QUEUE - 1) {}
		~SI2b_ArrQueue() {}
		i_2b Push(i_2b _data) {
			if (inp < lim) {
				if (inp + 1 == out) return -1;
				arr[inp] = _data; ++inp;
				return 0;
			}
			if (out == 0) return -1;
			arr[inp] = _data; inp = 0;
			return 0;
		}
		i_2b Pop() {
			if (out == inp) return -1;
			if (out < lim) {
				#ifdef _DEBUG
					i_2b tpm = arr[out];
					arr[out] = -2;
					++out;
					return tpm;
				#else
					++out;
					return arr[out - 1];
				#endif
			}
			if (inp == 0) return -1;
			out = 0;
			return arr[lim];
		}
		DBGONLY( __forceinline void Print() {
			std::cout << "QUEUE_ARRAY:" << std::endl;
			for (u_2b i = 0; i < GMTH_ARR_QUEUE; ++i) {
				std::cout
					<< "\t[" << i << "]\t  value = " << std::dec << arr[i]
					<< (i == inp ? "  <- INP" : "")
					<< (i == out ? "  <- OUT" : "")
					<< std::endl;
			}
			std::cout << std::endl;
		});
	};
#endif // GMTH_ARR_QUEUE

#ifdef GMTH_LIST_STRCT
	struct SI2b_ManagerList;
	struct SI2b_ForwardList {
	private:
		struct SItem {
			i_2b value;
			SItem* next;
			SItem(const i_2b& _val, SItem* _next = nullptr) : value(_val), next(_next) {}
			~SItem() { value = -1; next = nullptr; }
		};
		SItem* lst;
		void Clear() {
			if (lst == nullptr) return;
			while (lst != nullptr) {
				SItem* tmp = lst;
				lst = lst->next;
				delete tmp;
			}
		}
		friend SI2b_ManagerList;
	public:
		SI2b_ForwardList(): lst(nullptr) {}
		~SI2b_ForwardList() { Clear(); }
	};

	struct SI2b_ManagerList {
	private:
		SI2b_ForwardList* list_ptr;
		SI2b_ForwardList::SItem** cur;
    public:
		SI2b_ManagerList() : list_ptr(nullptr), cur(nullptr) {}
        ~SI2b_ManagerList() { Release(); }
		__forceinline void Attach(SI2b_ForwardList* _list_ref) {
			list_ptr = _list_ref;
			cur = &(list_ptr->lst);
		}
		__forceinline void Release() {
			list_ptr = nullptr; 
			cur = nullptr;
		}
		__forceinline void First() {
			if (list_ptr == nullptr) return;
			cur = &(list_ptr->lst);
		}
		__forceinline void deleteList() {
			if (list_ptr == nullptr) return;
			list_ptr->Clear();
		}
		__forceinline i_2b PushItem(const i_2b& value) {
			if (cur == nullptr) {
				return -1;
			}
			list_ptr->lst = new SI2b_ForwardList::SItem(value, list_ptr->lst);
			return 0;
		}
		__forceinline void RemoveItem() {
			if (cur == nullptr) return;
			if (*cur == nullptr) return;
			SI2b_ForwardList::SItem* to_delete = *cur;
			*cur = to_delete->next;
			delete to_delete;
        }
		__forceinline i_2b NextItem() {
			if (cur == nullptr) return-1;
            if ((*cur)->next == nullptr) return-1;
            cur = &((*cur)->next);
            return 0;
        }
		__forceinline i_2b DataItem() {
			if (cur == nullptr) return -1;
            if (*cur == nullptr) return -1;
            return (*cur)->value;
        }
		DBGONLY(__forceinline void Print() {
			if (list_ptr == nullptr) {
				std::cout << "\t< Ox" << std::hex << (u_8b)&list_ptr
					<< " > List_Manager _data< Ox" << std::hex << (u_8b)list_ptr << " >" << std::endl;
				std::cout << "\t< Ox" << std::hex << (u_8b)&cur
					<< " > List_Manager _curs< Ox" << std::hex << (u_8b)cur << " >" << std::endl;
				return;
			}
			if (list_ptr->lst == nullptr) {
				std::cout << "\t< Ox" << std::hex << (u_8b)&list_ptr
					<< " > List_Manager _data< Ox" << std::hex << (u_8b)list_ptr << " >" << std::endl;
				std::cout << "\t< Ox" << std::hex << (u_8b)&cur
					<< " > List_Manager _curs< Ox" << std::hex << (u_8b)cur << " >" << std::endl;
				std::cout << "\t< Ox" << std::hex << (u_8b)&list_ptr->lst
					<< " > List_Source  _head< Ox" << std::hex << (u_8b)list_ptr->lst << " > " << std::endl;
				return;
			}
			u_2b indx = 0;
			SI2b_ForwardList::SItem* tmp = list_ptr->lst;
			std::cout << "\t< Ox" << std::hex << (u_8b)&list_ptr
				<< " > List_Manager _data< Ox" << std::hex << (u_8b)list_ptr << " >" << std::endl;
			std::cout << "\t< Ox" << std::hex << (u_8b)&cur
				<< " > List_Manager _curs< Ox" << std::hex << (u_8b)cur << " >" << std::endl;
			std::cout << "\t< Ox" << std::hex << (u_8b)&list_ptr->lst
				<< " > List_Source  _head< Ox" << std::hex << (u_8b)list_ptr->lst << " > " << std::endl;
			while (tmp != nullptr) {
				std::cout
					<< "\t\t[" << std::dec << indx << "] < Ox" << std::hex << (u_8b)tmp
					<< " > : DATA[ " << std::dec << (i_8b)tmp->value
					<< " ] NEXT[ Ox" << std::hex << (u_8b)tmp->next << " ]";
				if (tmp == list_ptr->lst) std::cout << "\t  <- HEAD";
				if (tmp == *cur) std::cout << "\t  <- CURS";
				std::cout << std::endl;
				tmp = tmp->next; ++indx;
			}
			std::cout << std::dec << std::endl;
		} );
	};
#endif//GMTH_LIST_STRCT
}
#endif //_EMG_MATH_ATTACH_
