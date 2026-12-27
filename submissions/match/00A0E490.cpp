// flags: icl
int __stdcall Gimex_Read_90CD65(void *stream, void *dst, int n);
bool __stdcall Gimex_Seek_90CDB3(void *stream, __int64 offset);
int png_check_sig(unsigned char *sig, int num);
#pragma code_seg(".text$00A0E490")
// Tells how sure we are that the stream is a PNG file: 100 for the full 8-byte signature, 50 for its first 4 bytes, 0 otherwise.
int __stdcall PNG_is_A0E490(void *stream)
{
	unsigned char sig[8];
	int match;
	Gimex_Seek_90CDB3(stream, 0);
	Gimex_Read_90CD65(stream, sig, 8);
	match = png_check_sig(sig, 8);
	if (match) {
		match = 100;
	} else {
		match = png_check_sig(sig, 4);
		if (match)
			match = 50;
	}
	return match;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
