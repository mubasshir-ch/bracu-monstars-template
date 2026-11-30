/**
 * Author: BRACU_Monstars
 * Date: 2026-11-30
 * Description: ostream printer for \_\_int128.
 */
#pragma once

ostream& operator<<(ostream& os, __int128 x) {
	if (x == 0) return os << '0';
	__uint128_t u = x < 0 ? (os << '-', -(__uint128_t)x) : x;
	string s;
	for (; u; u /= 10) s += char('0' + u % 10);
	return reverse(all(s)), os << s;
}
