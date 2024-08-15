/*
 * This file is part of liblcf. Copyright (c) 2019 liblcf authors.
 * https://github.com/EasyRPG/liblcf - https://easyrpg.org
 *
 * liblcf is Free/Libre Open Source Software, released under the MIT License.
 * For the full copyright and license information, please view the COPYING
 * file that was distributed with this source code.
 */

#ifndef LCF_ENCODER_H
#define LCF_ENCODER_H
#include <vector>
#include <string>

#if LCF_SUPPORT_ICU
class UConverter;
#endif

class Encoder {
	public:
		explicit Encoder(std::string encoding);

		Encoder(const Encoder&) = delete;
		Encoder& operator=(const Encoder&) = delete;

		~Encoder();

		void Encode(std::string& str);
		void Decode(std::string& str);

		bool IsOk() const;

		const std::string& GetEncoding() const;
	private:
#if LCF_SUPPORT_ICU
		void Init();
		void Reset();
		void Convert(std::string& str, UConverter* conv_dst, UConverter* conv_src);

		UConverter* _conv_storage = nullptr;
		UConverter* _conv_runtime = nullptr;
#else
		void Init();
		void Reset() {}
		void Convert(std::string& str, int conv_dst, int conv_src);

		int _conv_storage = 0;
		int _conv_runtime = 0;
#endif
		std::vector<char> _buffer;
		std::string _encoding;
};


inline const std::string& Encoder::GetEncoding() const {
	return _encoding;
}

#endif
