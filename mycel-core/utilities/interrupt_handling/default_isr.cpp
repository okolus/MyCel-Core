
void __attribute__((weak)) unhandled_handler() noexcept
{
	while (true)
	{
		__asm("nop");
	}
}

[[noreturn]] void __attribute__((weak)) error_handler() noexcept
{
	while (true)
	{
		__asm("nop");
	}
}
