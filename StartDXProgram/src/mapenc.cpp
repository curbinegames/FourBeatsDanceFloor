
#include <vector>
#include <string>

#include <DxLib.h>

#include <sancur.h>
#include <stdcur.h>
#include <strcur.h>
#include <strcurpp.h>
#include <datacur.h>
#include <UTF8_conv.h>

#include <save.h>
#include <system.h>

#include <mapenc.h>

#define ISNOTE(c) ( \
	(c) == '-' ||   \
	(c) == '.' ||   \
	(c) == '*' ||   \
	(c) == 'u' ||   \
	(c) == 'd' ||   \
	(c) == 'l' ||   \
	(c) == 'r' ||   \
	(c) == 'f' ||   \
	(c) == 'b' ||   \
	(c) == 'j' ||   \
	(c) == 'c' ||   \
	(c) == '1' ||   \
	(c) == '2' ||   \
	(c) == '3' ||   \
	(c) == '4'      \
)

#define ISPASSLYRICS(c) ( \
	(c) == 'k' ||         \
	(c) == 'l' ||         \
	(c) == 'r' ||         \
	(c) == 'z' ||         \
	(c) == 'g' ||         \
	(c) == 'h' ||         \
	(c) == 'y' ||         \
	(c) == 'd'            \
)

#define ISLYRICS(c) ( \
	(c) == '.' ||   \
	(c) == '/' ||   \
	(c) == 'f' ||   \
	(c) == 'a' ||   \
	(c) == 'i' ||   \
	(c) == 'u' ||   \
	(c) == 'e' ||   \
	(c) == 'o' ||   \
	(c) == 's' ||   \
	(c) == 't' ||   \
	(c) == 'm' ||   \
	(c) == 'w' ||   \
	(c) == 'b' ||   \
	(c) == 'p' ||   \
	(c) == 'v' ||   \
	(c) == 'n' ||   \
	ISPASSLYRICS(c) \
)

typedef struct FBDF_map_enc_s {
	double now_bpm      = 120;
	uint   now_block    = 4;
	uint   now_shutpos  = 0;
	double now_shuttime = 0;
	uint   measure      = 4; // tja nps 専用
	uint   measure_u    = 4; // tja nps 専用
	double scroll       = 1; // nps 専用
} FBDF_map_enc_t;

#if 1 /* ノーツデータ系 */

static FBDF_note_motion_assign_et GetMotionAssign(char c) {
	FBDF_note_motion_assign_et ret = FBDF_NOTE_MOTION_ASSIGN_NONE;
	switch (c) {
	case 'u':
		ret = FBDF_NOTE_MOTION_ASSIGN_UP;
		break;
	case 'd':
		ret = FBDF_NOTE_MOTION_ASSIGN_DOWN;
		break;
	case 'l':
		ret = FBDF_NOTE_MOTION_ASSIGN_LEFT;
		break;
	case 'r':
		ret = FBDF_NOTE_MOTION_ASSIGN_RIGHT;
		break;
	case 'f':
		ret = FBDF_NOTE_MOTION_ASSIGN_FRONT;
		break;
	case 'b':
		ret = FBDF_NOTE_MOTION_ASSIGN_BACK;
		break;
	case 'j':
		ret = FBDF_NOTE_MOTION_ASSIGN_JUMP;
		break;
	case 'c':
		ret = FBDF_NOTE_MOTION_ASSIGN_CLAP;
		break;
	case 'v':
		ret = FBDF_NOTE_MOTION_ASSIGN_VPOSE;
		break;
	case 't':
		ret = FBDF_NOTE_MOTION_ASSIGN_TURN;
		break;
	case '1':
		ret = FBDF_NOTE_MOTION_ASSIGN_1;
		break;
	case '2':
		ret = FBDF_NOTE_MOTION_ASSIGN_2;
		break;
	case '3':
		ret = FBDF_NOTE_MOTION_ASSIGN_3;
		break;
	case '4':
		ret = FBDF_NOTE_MOTION_ASSIGN_4;
		break;
	}
	return ret;
}

/**
 * 再帰関数。0 <= block <= 6 で終了。
 * block は再帰されるたびに半分または1/3になる。
 * block 26 -> 13,13 -> 7,6,7,6 -> 4,3,6,4,3,6
 * block 45 -> 15,15,15 -> 5,5,5,5,5,5,5,5,5
 * block 49 -> 24,25 -> 8,8,8,12,13 -> 4,4,4,4,4,4,4,4,4,7,6 -> 4,4,4,4,4,4,4,4,4,4,3,6
 */
static FBDF_Play_note_btn_et GetNoteButton(uint block, uint ic) {
	FBDF_Play_note_btn_et ret = FBDF_PLAY_NOTE_BTN_1;
	switch (block) {
	case 0: /* ???? */
	case 1: /* 1 */
		ret = FBDF_PLAY_NOTE_BTN_1;
		break;
	case 2: /* 13 */
		switch (ic) {
		case 0:
			ret = FBDF_PLAY_NOTE_BTN_1;
			break;
		case 1:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		}
		break;
	case 3: /* 123 */
	case 4: /* 1234 */
		switch (ic) {
		case 0:
			ret = FBDF_PLAY_NOTE_BTN_1;
			break;
		case 1:
			ret = FBDF_PLAY_NOTE_BTN_2;
			break;
		case 2:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		case 3:
			ret = FBDF_PLAY_NOTE_BTN_4;
			break;
		}
		break;
	case 5: /* 12343 */
		switch (ic) {
		case 0:
			ret = FBDF_PLAY_NOTE_BTN_1;
			break;
		case 1:
			ret = FBDF_PLAY_NOTE_BTN_2;
			break;
		case 2:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		case 3:
			ret = FBDF_PLAY_NOTE_BTN_4;
			break;
		case 4:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		}
		break;
	case 6: /* 123432 */
		switch (ic) {
		case 0:
			ret = FBDF_PLAY_NOTE_BTN_1;
			break;
		case 1:
			ret = FBDF_PLAY_NOTE_BTN_2;
			break;
		case 2:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		case 3:
			ret = FBDF_PLAY_NOTE_BTN_4;
			break;
		case 4:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		case 5:
			ret = FBDF_PLAY_NOTE_BTN_2;
			break;
		}
		break;
	case 7: /* 1234234 */
		switch (ic) {
		case 0:
			ret = FBDF_PLAY_NOTE_BTN_1;
			break;
		case 1:
			ret = FBDF_PLAY_NOTE_BTN_2;
			break;
		case 2:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		case 3:
			ret = FBDF_PLAY_NOTE_BTN_4;
			break;
		case 4:
			ret = FBDF_PLAY_NOTE_BTN_2;
			break;
		case 5:
			ret = FBDF_PLAY_NOTE_BTN_3;
			break;
		case 6:
			ret = FBDF_PLAY_NOTE_BTN_4;
			break;
		}
		break;
	default:
		if ((block % 3) == 0) {
			/* 3等分して再計算 */
			uint next_block = block / 3;
			while (next_block <= ic) { ic -= next_block; }
			ret = GetNoteButton(next_block, ic);
		}
		else if ((block % 2) == 0) {
			/* 半分に分けて再計算 */
			uint next_block = block / 2;
			if (next_block <= ic) { ic -= next_block; }
			ret = GetNoteButton(next_block, ic);
		}
		else {
			/* 半分に分けて再計算。余った分は前半に適用 */
			uint next_block = block / 2 + 1;
			if (next_block <= ic) {
				ic -= next_block;
				next_block -= 1;
			}
			ret = GetNoteButton(next_block, ic);
		}
		break;
	}
	return ret;
}

/* color_forceは基本0、1~4にすると強制的にその色になる */
static void GetNoteOne(
	FBDF_map_t &map, const FBDF_map_enc_t &option, char ch, uint count, uint color_force = 0
) {
	FBDF_note_t dest;
	dest.motion = GetMotionAssign(ch);
	if (option.now_block == 2 && count == 1) {
		dest.pos = option.now_shutpos + 2;
	}
	else {
		dest.pos = option.now_shutpos + count;
	}
	dest.btn = GetNoteButton(option.now_block, count);
	dest.len = 99;
	if (!map.note.empty()) {
		FBDF_note_t before_note = map.note.lastData();
		map.note.pop_back();
		before_note.len = (dest.pos > before_note.pos) ? (dest.pos - before_note.pos) : (1);
		map.note.push_back(before_note);
	}
	dest.time = (
		60000 * 4 * count /
		(option.now_bpm * option.scroll * option.measure_u * option.now_block) +
		game_option.note_offset_timing + option.now_shuttime
		);
	dest.mtime = 750;
	if (!map.note.empty()) {
		FBDF_note_t before_note = map.note.lastData();
		map.note.pop_back();
		before_note.mtime = dest.time - before_note.time;
		map.note.push_back(before_note);
	}
	dest.bpm = option.now_bpm;
	{
		auto it = map.scroll.searchData(dest.time);
		dest.vtime = dest.time * it.speed + it.basetime;
	}
	if (IS_BETWEEN(1, color_force, 4)) { dest.btn = (FBDF_Play_note_btn_et)color_force; }
	map.note.push_back(dest);
}

/**
 * @brief ノーツ情報を読み込む。ブロック版。
 * @param[out] map 格納先
 * @param[in] buf 読み込む文字列。ブロック単位
 * @param[out] option 譜面読み込みのオプション
 * @return FBDF_mapenc_error_et エラー情報
 */
static FBDF_mapenc_error_et GetNoteBlock(FBDF_map_t &map, char const *buf, FBDF_map_enc_t &option) {
	if (map.note.isfull()) { /* ノーツ数が2000に達していたらこれ以上読み込まない */
		FBDF_LOG_ERROR("ノーツ数が多すぎます!");
		return FBDF_MAPENC_ERROR_NOTE_FULL;
	}
	if (option.now_block == 0) { /* ブロック数0とか意味わからんもの定義してないからダメ */
		FBDF_LOG_ERROR("ブロック数に0を指定してノーツを読み込もうとしました。");
		return FBDF_MAPENC_ERROR_OPTION;
	}
	for (size_t ic = 0; ic < option.now_block; ic++) { /* ノーツに関係しない文字が一個でもあったらダメ */
		if (!ISNOTE(buf[ic])) {
			std::string str_buf = "ノーツに関係ない文字が混ざっています。(";
			str_buf += buf[ic];
			str_buf += ')';
			FBDF_LOG_ERROR(str_buf.c_str());
			return FBDF_MAPENC_ERROR_INVALID_NOTE_CHAR;
		}
	}

	bool asterisk_frag = false;

	/**
	 * '*'を使うとき
	 * BLOCK4限定
	 * **-- -> 123|43
	 * --** -> 12|432
	 * **** -> 123|432
	 * ---- -> 12|43 (理屈的にこうなる)
	 * *--- -> 12|43 (悪用できるね★)
	 * -*-- -> 123|43
	 * --*- -> 12|43
	 * ---* -> 12|432
	 */
	if (option.now_block == 4) {
		if (buf[0] == '*' || buf[1] == '*' || buf[2] == '*' || buf[3] == '*') {
			asterisk_frag = true;
		}
	}

	for (size_t ic = 0; ic < option.now_block; ic++) {
		if (asterisk_frag) {
			if (buf[ic] != '.') {
				if (buf[ic] == '*') {
					int block_set = option.now_block;
					option.now_block = option.now_block * 3 / 2;
					switch (ic) {
					case 0:
						GetNoteOne(map, option, buf[ic], 0);
						break;
					case 1:
						GetNoteOne(map, option, buf[ic], 1);
						GetNoteOne(map, option, buf[ic], 2);
						break;
					case 2:
						GetNoteOne(map, option, buf[ic], 3);
						break;
					case 3:
						GetNoteOne(map, option, buf[ic], 4);
						GetNoteOne(map, option, buf[ic], 5);
						break;
					}
					option.now_block = block_set;
				}
				else {
					if (ic == 2) {
						GetNoteOne(map, option, buf[ic], ic, 4);
					}
					else if (ic == 3) {
						GetNoteOne(map, option, buf[ic], ic, 3);
					}
					else {
						GetNoteOne(map, option, buf[ic], ic);
					}
				}
			}
		}
		else {
			if (buf[ic] != '.') {
				GetNoteOne(map, option, buf[ic], ic);
			}
		}

		if (map.note.isfull()) {
			FBDF_LOG_ERROR("ノーツ数が多すぎます!");
			map.Etime = map.note.lastData().time;
			return FBDF_MAPENC_ERROR_NOTE_FULL;
		}
	}
	if (option.now_block <= 2) {
		option.now_shutpos += 4;
	}
	else {
		option.now_shutpos += option.now_block;
	}
	option.now_shuttime += 60000 * 4 / (double)(option.now_bpm * option.scroll * option.measure_u);
	map.blockNo++;
	return FBDF_MAPENC_ERROR_NONE;
}

/**
 * @brief ノーツ情報を読み込む。文字列版。
 * @param[out] map 格納先
 * @param[in] buf 読み込む文字列
 * @param[out] option 譜面読み込みのオプション
 * @return FBDF_mapenc_error_et エラー情報
 */
static FBDF_mapenc_error_et GetNoteLine(FBDF_map_t &map, const char *buf, FBDF_map_enc_t &option) {
	FBDF_mapenc_error_et err = FBDF_MAPENC_ERROR_NONE;
	std::string strbuf = buf;

	while (0 < strbuf.size()) {
		err = GetNoteBlock(map, strbuf.c_str(), option);
		if (err != FBDF_MAPENC_ERROR_NONE) {
			return err;
		}
		strbuf.erase(0, option.now_block);
	}

	return FBDF_MAPENC_ERROR_NONE;
}

/**
 * @brief base.txt, map.txtの共通コマンドを処理する
 * @return bool true:検知した, false:検知しなかった
 */
static bool FBDF_Mapenc_GetsCmdGeneral(FBDF_map_t &map, FBDF_map_enc_t &option, char buf[]) {
	if (buf[0] == _T('\n')) { return true; } /* 改行のみを検知、何もせず正常終了。 */
	if (buf[0] == _T('\0')) { return true; } /* 空文字を検知、何もせず正常終了。 */
	if (buf[0] == _T(';')) { return true; } /* コメント文を検知、何もせず正常終了。 */
	if (strands(buf, "NAME:")) {
		strmods(buf, 5);
		map.music_name = buf;
		if (map.music_name.back() == '\n') { map.music_name.pop_back(); }
		map.music_name = UTF8_converter(map.music_name);
		return true;
	}
	if (strands(buf, "ARTIST:")) {
		strmods(buf, 7);
		map.artist_name = buf;
		if (map.artist_name.back() == '\n') { map.artist_name.pop_back(); }
		map.artist_name = UTF8_converter(map.artist_name);
		return true;
	}
	if (strands(buf, "BPM:")) {
		strmods(buf, 4);
		if (!map.bpm_inited) {
			map.bpm = strsansD(buf, 256);
			map.bpm_inited = true;
		}
		option.now_bpm = strsansD(buf, 256);
		return true;
	}
	if (strands(buf, "LEVEL:")) {
		strmods(buf, 6);
		map.user_level = strtol(buf, NULL, 10);
		return true;
	}
	if (strands(buf, "OFFSET:")) {
		strmods(buf, 7);
		map.offset = strtol(buf, NULL, 10);
		option.now_shuttime = map.offset;
		return true;
	}
	if (strands(buf, "PREVIEW:")) {
		strmods(buf, 8);
		map.pre_time = strtol(buf, NULL, 10);
		return true;
	}
	if (strands(buf, "SAMP_RATE:")) {
		strmods(buf, 10);
		map.samp_rate = strtol(buf, NULL, 10);
		return true;
	}
	if (strands(buf, "LINK:")) {
		/* 曲へのリンク。スルーでOK */
		return true;
	}
	return false;
}

/**
 * @brief 譜面を読み込む
 * @param[out] map 格納先
 * @param[in] nex_music 譜面ファイルのパス
 * @return FBDF_mapenc_error_et エラー情報
 */
static FBDF_mapenc_error_et FBDF_MapLoadOneCap(FBDF_map_t &map, FBDF_map_enc_t &option, const char *nex_music) {
	char buf[256];
	char musicPath[96];
	bool bpm_inited = false;
	FBDF_mapenc_error_et err = FBDF_MAPENC_ERROR_NONE;

	FILE *fp = NULL;

	strcpy_s(musicPath, sizeof(musicPath), nex_music);

	fopen_s(&fp, musicPath, "r");
	if (fp == NULL) {
		std::string buf = "couldn't open file: ";
		buf += musicPath;
		FBDF_LOG_ERROR(buf.c_str());
		return FBDF_MAPENC_ERROR_FILE;
	}

	map.scroll.push_back(0, { 0, 1 });

	while (fgets(buf, 256, fp) != NULL) {
		if (FBDF_Mapenc_GetsCmdGeneral(map, option, buf)) { continue; }
		if (strands(buf, "BLOCK:")) {
			strmods(buf, 6);
			option.now_block = strtol(buf, NULL, 10);
		}
		else if (strands(buf, "HS:")) {
			/* HS:<block位置>/<速度> */
			int temp = 0;
			int time_buf = 0;
			FBDF_scroll_data_t data_buf;
			strmods(buf, 3);
			time_buf = option.now_shuttime +
				60000 * strsans2(buf) / option.now_bpm / option.now_block;
			strnex_2(buf, 256);
			data_buf.speed = strsans2(buf);
			temp = time_buf * map.scroll.lastData().speed + map.scroll.lastData().basetime;
			data_buf.basetime = temp - data_buf.speed * time_buf;
			map.scroll.push_back(time_buf, data_buf);
		}
		else if (strands(buf, "STOP:")) {
			/* STOP:<block位置>/<長さ[block数]> */
			int temp = 0;
			int time_buf = 0;
			int time_buf2 = 0;
			FBDF_scroll_data_t data_buf;
			FBDF_scroll_data_t data_buf2;

			strmods(buf, 5);
			time_buf = option.now_shuttime +
				60000 * strsans2(buf) / option.now_bpm / option.now_block;
			data_buf.speed = 0;
			temp = time_buf * map.scroll.lastData().speed + map.scroll.lastData().basetime;
			data_buf.basetime = temp - data_buf.speed * time_buf;

			strnex_2(buf, 256);
			time_buf2 = time_buf + 60000 * strsans2(buf) / option.now_bpm / option.now_block;
			data_buf2.speed = map.scroll.lastData().speed;
			data_buf2.basetime = map.scroll.lastData().basetime - 60000 * strsans2(buf) / option.now_bpm / option.now_block;
			map.scroll.push_back(time_buf , data_buf );
			map.scroll.push_back(time_buf2, data_buf2);
		}
		else {
			for (size_t i = 0; buf[i] != '\0'; i++) {
				if (buf[i] == '\n') {
					buf[i] = '\0';
					break;
				}
			}
			FBDF_mapenc_error_et err_buf = GetNoteLine(map, buf, option);
			if (err_buf != FBDF_MAPENC_ERROR_NONE) { err = err_buf; } /* エラーあっても最後まで読み切る */
		}
	}
	fclose(fp);

	map.Etime = map.note.lastData().time;
	/* ラストノート挿入 */ {
		FBDF_note_t buf_note;
		map.note.push_back(buf_note);
	}

#if (FBDF_LOG_LEVEL_DEF <= 1)
	{
		std::string log = "ノーツ数: ";
		log += std::to_string(map.note.size());
		FBDF_LOG_INFO(log.c_str());
	}
#endif
	if (err != FBDF_MAPENC_ERROR_NONE) {
		std::string buf = "(";
		buf += musicPath;
		buf += ")譜面解析中にエラーが起きました。";
		FBDF_LOG_ERROR(buf.c_str());
	}

	return err;
}

/**
 * @brief 譜面を読み込む
 * @param[out] map 格納先
 * @param[in] folder_name フォルダーの名前
 * @param[in] dif_type 難易度
 * @return FBDF_mapenc_error_et エラー情報
 */
FBDF_mapenc_error_et FBDF_MapLoadOne(
	FBDF_map_t &map, const char *folder_name, FBDF_dif_type_ec dif_type
) {
	bool match_dif = true;
	char str_buf[256] = "";
	FILE *fp = NULL;
	std::string base_path = "";
	std::string map_path = "";
	FBDF_map_enc_t option;

	map.music_name = folder_name; /* 初期値として登録 */

	base_path = "music/";
	base_path += folder_name;
	base_path += "/base.txt";
	fopen_s(&fp, base_path.c_str(), "r");

	if (fp == NULL) { /* base.txtがなかったら、map.txtをNORMAL譜面として読み込む */
		if (dif_type != FBDF_dif_type_ec::NORMAL) { return FBDF_MAPENC_ERROR_FILE; }
		map_path = "music/";
		map_path += folder_name;
		map_path += "/map.txt";
		return FBDF_MapLoadOneCap(map, option, map_path.c_str());
	}

	while (fgets(str_buf, 256, fp) != NULL) {
		if (strands(str_buf, "[all]")) {
			match_dif = true;
		}
		else if (strands(str_buf, "[light]")) {
			match_dif = (dif_type == FBDF_dif_type_ec::LIGHT);
		}
		else if (strands(str_buf, "[normal]")) {
			match_dif = (dif_type == FBDF_dif_type_ec::NORMAL);
		}
		else if (strands(str_buf, "[hyper]")) {
			match_dif = (dif_type == FBDF_dif_type_ec::HYPER);
		}

		if (!match_dif) { continue; }

		if (FBDF_Mapenc_GetsCmdGeneral(map, option, str_buf)) { continue; }

		if (strands(str_buf, "MAP:")) {
			strmods(str_buf, 4);
			map.map_file_name = str_buf;
			if (map.map_file_name.back() == '\n') { map.map_file_name.pop_back(); }
			map.map_file_name = UTF8_converter(map.map_file_name);
		}
	}

	fclose(fp);

	map_path = "music/";
	map_path += folder_name;
	map_path += '/';
	map_path += map.map_file_name;

	return FBDF_MapLoadOneCap(map, option, map_path.c_str());
}

#endif /* ノーツデータ系 */

#if 1 /* 歌詞データ系 */

static FBDF_mapenc_error_et GetLyricsBlock(
	tvec<FBDF_lyrics_mat_et> &lyrics, const std::string &buf, FBDF_map_enc_t &option
) {
	if (lyrics.isfull()) { /* 歌詞数が2000に達していたらこれ以上読み込まない */
		FBDF_LOG_ERROR("歌詞数が多すぎます!");
		return FBDF_MAPENC_ERROR_NOTE_FULL;
	}
	if (option.now_block == 0) { /* ブロック数0とか意味わからんもの定義してないからダメ */
		FBDF_LOG_ERROR("ブロック数に0を指定してノーツを読み込もうとしました。");
		return FBDF_MAPENC_ERROR_OPTION;
	}
	for (size_t ic = 0; ic < option.now_block; ic++) { /* 歌詞に関係しない文字が一個でもあったらダメ */
		if (!ISLYRICS(buf[ic])) {
			std::string log = "歌詞に関係ない文字が混ざっています。 (";
			log += buf[ic];
			log += ")";
			FBDF_LOG_ERROR(log.c_str());
			return FBDF_MAPENC_ERROR_INVALID_NOTE_CHAR;
		}
	}

	for (size_t ic = 0; ic < option.now_block; ic++) {
		int time_buf;
		FBDF_lyrics_mat_et data_buf;
		if (buf[ic] != '.' && !ISPASSLYRICS(buf[ic])) {
			switch (buf[ic]) {
			case 'a':
				data_buf = FBDF_LYRICS_MAT_A;
				break;
			case 'i':
			case 's':
			case 't':
			case 'f':
			case 'v':
				data_buf = FBDF_LYRICS_MAT_I;
				break;
			case 'u':
			case 'w':
				data_buf = FBDF_LYRICS_MAT_U;
				break;
			case 'e':
				data_buf = FBDF_LYRICS_MAT_E;
				break;
			case 'o':
				data_buf = FBDF_LYRICS_MAT_O;
				break;
			case 'n':
			case 'm':
			case 'b':
			case 'p':
				data_buf = FBDF_LYRICS_MAT_N;
				break;
			case '/':
				data_buf = FBDF_LYRICS_MAT_FREE;
				break;
			}
			time_buf = (
				60000 * 4 * ic /
				(option.now_bpm * option.scroll * option.measure_u * option.now_block) +
				game_option.note_offset_timing + option.now_shuttime
			);

			if (lyrics.lastData() != data_buf) { lyrics.push_back(time_buf, data_buf); }

			if (lyrics.isfull()) {
				FBDF_LOG_ERROR("歌詞数が多すぎます!");
				return FBDF_MAPENC_ERROR_NOTE_FULL;
			}
		}
	}
	option.now_shutpos += option.now_block;
	option.now_shuttime += 60000 * 4 / (double)(option.now_bpm * option.scroll * option.measure_u);
	return FBDF_MAPENC_ERROR_NONE;
}

static FBDF_mapenc_error_et GetLyricsLine(
	tvec<FBDF_lyrics_mat_et> &lyrics, const std::string &buf, FBDF_map_enc_t &option
) {
	FBDF_mapenc_error_et err = FBDF_MAPENC_ERROR_NONE;
	std::string strbuf = buf;

	while (0 < strbuf.size()) {
		err = GetLyricsBlock(lyrics, strbuf, option);
		if (err != FBDF_MAPENC_ERROR_NONE) {
			return err;
		}
		strbuf.erase(0, option.now_block);
	}

	return FBDF_MAPENC_ERROR_NONE;
}

FBDF_mapenc_error_et FBDF_Mapenc_LyricsEnc(
	tvec<FBDF_lyrics_mat_et> &lyrics, const char *folder_name
) {
	char buf[256] = "";
	std::string bufstr;
	FILE *fp;
	std::string file_path;
	FBDF_mapenc_error_et err = FBDF_MAPENC_ERROR_NONE;
	FBDF_map_enc_t option;

	lyrics.clear();
	lyrics.push_back(0, FBDF_LYRICS_MAT_FREE);

	file_path  = "music/";
	file_path += folder_name;
	file_path += "/lyrics.txt";
	fopen_s(&fp, file_path.c_str(), "r");

	if (fp == nullptr) { return FBDF_MAPENC_ERROR_FILE; }
	
	while (fgets(buf, 256, fp) != NULL) {
		bufstr = buf;
		{
			size_t pos = bufstr.find("\n");
			if (pos != std::string::npos) { bufstr.erase(pos, 1); }
		}
		if (bufstr[0] == _T(';')) {
			; // nothing
		}
		else if (strandspp(bufstr, "BPM:")) {
			bufstr.erase(0, 4);
			option.now_bpm = strsanDpp(bufstr, 6, 120);
		}
		else if (strandspp(bufstr, "OFFSET:")) {
			bufstr.erase(0, 7);
			option.now_shuttime = strsanpp(bufstr, 0);
		}
		else if (strandspp(bufstr, "BLOCK:")) {
			bufstr.erase(0, 6);
			option.now_block = strsanpp(bufstr, 4);
		}
		else {
			FBDF_mapenc_error_et err_buf = GetLyricsLine(lyrics, bufstr, option);
			if (err_buf != FBDF_MAPENC_ERROR_NONE) { err = err_buf; } /* エラーあっても最後まで読み切る */
		}
	}

	fclose(fp);

	return FBDF_MAPENC_ERROR_NONE;
}

#endif /* 歌詞データ系 */
