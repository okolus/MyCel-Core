/*
 BSD 3-Clause License

 Copyright (c) 2026, Philipp Rimmele (developer@philipp-rimmele.de) & Valentin Felder (fritz-valentin@web.de)

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions are met:

 1. Redistributions of source code must retain the above copyright notice, this
    list of conditions and the following disclaimer.

 2. Redistributions in binary form must reproduce the above copyright notice,
    this list of conditions and the following disclaimer in the documentation
    and/or other materials provided with the distribution.

 3. Neither the name of the copyright holder nor the names of its
    contributors may be used to endorse or promote products derived from
    this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#pragma once

#include <concepts>
#include <cstdint>
#include <type_traits>
#include <utility>


namespace mycel::mmio
{
	// CONCEPTS
	namespace concepts
	{
		// Concept to validate a class being a read & writable Register
		template<class R>
		concept Register = requires(R r) {
			typename R::data_t;
			typename R::reg_id;
			{ r.read() } -> std::same_as<typename R::data_t>;
			r.write(typename R::data_t(0));
			r.mergeWrite();
		};
		
		// Concept to validate a class being a readable Register
		template<class R>
		concept ReadableRegister = requires(R r) {
			typename R::data_t;
			typename R::reg_id;
			{ r.read() } -> std::same_as<typename R::data_t>;
		};
		
		// Concept to validate a class being a writable Register
		template<class R>
		concept WritableRegister = requires(R r) {
			typename R::data_t;
			typename R::reg_id;
			r.write(typename R::data_t(0));
			r.mergeWrite();
		};
		
		// Concept to validate a class being a read & writable Field
		template<class F>
		concept Field = requires(F f) {
			typename F::data_t;
			typename F::reg_id;
			f.mask;
			f.offset;
			{ f.read() } -> std::same_as<typename F::data_t>;
			f.write(typename F::data_t(0));
		};
		
		// Concept to validate a class being a readable Field
		template<class F>
		concept ReadableField = requires(F f) {
			typename F::data_t;
			typename F::reg_id;
			f.mask;
			f.offset;
			{ f.read() } -> std::same_as<typename F::data_t>;
		};
		
		// Concept to validate a class being a writable Field
		template<class F>
		concept WritableField = requires(F f) {
			typename F::data_t;
			typename F::reg_id;
			f.mask;
			f.offset;
			f.write(typename F::data_t(0));
		};
		
		// Concept to validate a class being a read & writable Flag
		template<class F>
		concept Flag = requires(F f) {
			requires Field<F>;
			{ f.isSet() } -> std::same_as<bool>;
			f.set();
			f.clear();
			f.toggle();
		};
		
		// Concept to validate a class being a readable Flag
		template<class F>
		concept ReadableFlag = requires(F f) {
			requires ReadableField<F>;
			{ f.isSet() } -> std::same_as<bool>;
		};
		
		// Concept to validate a class being a writable Flag
		template<class F>
		concept WritableFlag = requires(F f) {
			requires WritableField<F>;
			f.set();
			f.clear();
		};
		
		// Concept to validate a class being a read & writable SpreadField
		template<class F>
		concept SpreadField = requires(F f) {
			typename F::data_t;
			typename F::reg_id;
			typename F::sections;
			f.mask;
			{ f.read() } -> std::same_as<typename F::data_t>;
			f.write(typename F::data_t(0));
		};
		
		// Concept to validate a class being a readable SpreadField
		template<class F>
		concept ReadableSpreadField = requires(F f) {
			typename F::data_t;
			typename F::reg_id;
			typename F::sections;
			f.mask;
			{ f.read() } -> std::same_as<typename F::data_t>;
		};
		
		// Concept to validate a class being a writable SpreadField
		template<class F>
		concept WritableSpreadField = requires(F f) {
			typename F::data_t;
			typename F::reg_id;
			typename F::sections;
			f.mask;
			f.write(typename F::data_t(0));
		};
		
		// Concept to validate that Type T is the same as "data_t" defined in class "Field" or it's underlying type
		template<class Field, typename T>
		concept FieldDataType = requires {
			requires std::same_as<T, typename Field::data_t>;
		};
		
		// Concept to validate that Field has specific Register ID
		template<class Field, typename RegID>
		concept FieldIdType = requires {
			requires std::same_as<RegID, typename Field::reg_id>;
		};
	}
	
	
	// DATATYPES
	
	// ___________________________________________________
	// Struct Type used as unique compiletime register ID.
	// Composed of 2 template parameters to specify the register type:
	// AdrOffset = Register Adress-offset relative to Parent
	// Parent = The parent element type (periphery or cluster class)	
	template<intptr_t AdrOffset, class Parent>
	struct RegisterID;
	
	// _________________________________________________________
	// Type declaration for unsigned integers of given bit-width
	template<uint8_t Width>
	using AutoFieldType = std::conditional_t<Width <= 1, bool,
		std::conditional_t<Width <= 8, uint8_t,
			std::conditional_t<Width <= 16, uint16_t,
				std::conditional_t<Width <= 32, uint32_t, uint64_t>>>>;
	
	// ___________________________________________________
	// Struct Type to describe a section of a SpreadField.
	template<uint8_t Offset, uint8_t Width, std::integral reg_t = AutoFieldType<Width + Offset>>
	struct FieldSection
	{
		static constexpr uint8_t offset = Offset;
		static constexpr uint8_t width = Width;
		static constexpr reg_t mask = ((reg_t(1) << Width) - 1) << Offset;
	};
	
	// ______________________________________________________
	// Variadic template Helper to handle SpreadField values.
	template<std::integral reg_t, typename...>
	struct SectionList;
	
	template<std::integral reg_t>
	struct SectionList<reg_t>
	{
		__attribute__((always_inline)) inline static constexpr reg_t getMask() noexcept
		{
			return 0;
		}
		template<std::integral T>
		__attribute__((always_inline)) inline static T recombineValue(reg_t reg, T buf = 0) noexcept
		{
			return buf;
		}

		template<std::integral T>
		__attribute__((always_inline)) inline static constexpr reg_t spreadValue(T& value) noexcept
		{
			return 0;
		}
	};
	
	template<std::integral reg_t, typename Section, typename ... Others>
	struct SectionList<reg_t, Section, Others...>
	{
		__attribute__((always_inline)) inline static constexpr reg_t getMask() noexcept
		{
			return reg_t(Section::mask) | SectionList<reg_t, Others...>::getMask();
		}
		template<std::integral T>
		__attribute__((always_inline)) inline static T recombineValue(reg_t reg, T buf = 0) noexcept
		{
			buf <<= Section::width;
			buf |= T((reg & reg_t(Section::mask)) >> Section::offset);
			return SectionList<reg_t, Others...>::template recombineValue<T>(reg, buf);
		}
		template<std::integral T>
		__attribute__((always_inline)) inline static reg_t spreadValue(T& value) noexcept
		{
			reg_t buf = SectionList<reg_t, Others...>::template spreadValue<T>(value);
			buf |= (reg_t(value) << Section::offset) & Section::mask;
			value >>= Section::width;
			return buf;
		}
	};
				
	
	// REGISTERS
	
	// ____________________________________________________________________________________
	// Class "MergeWriter" implements a Buffer for merged writes to multiple Fields at once
	template<typename ID, std::integral reg_t>
	class MergeWriter
	{
	private:
		volatile reg_t& reg;
		reg_t buf;

	public:
		using data_t = reg_t;
		using reg_id = ID;
			
		__attribute__((always_inline)) inline MergeWriter(volatile reg_t& reg, reg_t regValue) noexcept :
			reg(reg), buf(regValue)	{}

		__attribute__((always_inline)) inline void finish() noexcept {
			this->reg = this->buf;
		}

		template<class Field, typename T>
		requires concepts::WritableField<Field> && concepts::FieldDataType<Field, T> && concepts::FieldIdType<Field, ID>
		__attribute__((always_inline)) inline constexpr MergeWriter& add(Field field, const T value) noexcept
		{
			if constexpr (std::is_scoped_enum_v<T>)
			{
				if constexpr (std::is_same_v<std::underlying_type_t<T>, bool>)
				{ // Field is Flag
					if (std::to_underlying(value))
					{
						this->buf |= field.mask;
					}
					else
					{
						this->buf &= ~field.mask;
					}
				}
				else
				{
					this->buf &= ~field.mask;
					this->buf |= (reg_t(std::to_underlying(value)) << field.offset);
				}
			}
			else
			{
				if constexpr (std::is_same_v<T, bool>)
				{ // Field is Flag
					if (value)
					{
						this->buf |= field.mask;
					}
					else
					{
						this->buf &= ~field.mask;
					}
				}
				else
				{
					this->buf &= ~field.mask;
					this->buf |= (reg_t(value) << field.offset);
				}
			}
			return *this;
		}
		
		template<class Field, typename T>
		requires concepts::WritableSpreadField<Field> && concepts::FieldDataType<Field, T> && concepts::FieldIdType<Field, ID>
		__attribute__((always_inline)) inline constexpr MergeWriter& add(Field field, const T value) noexcept
		{
			if constexpr (std::is_scoped_enum_v<T>)
			{
				this->buf &= ~field.mask;
				auto raw_value = std::to_underlying(value);
				this->buf |= field.sections::spreadValue(raw_value);
			}
			else
			{
				this->buf &= ~field.mask;
				this->buf |= field.sections::spreadValue(value);
			}
			return *this;
		}
	};
	
	// ______________________________________________________________________________
	// Class "Register" wraps a single register, implementing read- & write-functions
	template<typename ID, std::integral reg_t>
	class Register
	{
	protected:
		volatile reg_t& reg;
		
	public:
		using data_t = reg_t;
		using reg_id = ID;
		
		__attribute__((always_inline)) inline Register(volatile reg_t& reg) noexcept : reg(reg) {}
		__attribute__((always_inline)) inline reg_t read() const noexcept { return this->reg; }
		__attribute__((always_inline)) inline void write(reg_t value) noexcept { this->reg = value; }
		__attribute__((always_inline)) inline MergeWriter<ID, reg_t> mergeWrite() noexcept
		{
			return MergeWriter<ID, reg_t>(this->reg, this->reg);
		}
	};
	
	// _______________________________________________________________________
	// Class "ReadonlyRegister" wraps a single register which can only be read
	template<typename ID, std::integral reg_t, reg_t ResetValue = 0x00>
	class ReadonlyRegister
	{
	protected:
		const volatile reg_t& reg;
		
	public:
		using data_t = reg_t;
		using reg_id = ID;
		
		__attribute__((always_inline)) inline ReadonlyRegister(const volatile reg_t& reg) noexcept : reg(reg) {}
		__attribute__((always_inline)) inline reg_t read() const noexcept { return this->reg; }
	};
	
	// ____________________________________________________________________________
	// Class "WriteonlyRegister" wraps a single register which can only be written.
	template<typename ID, std::integral reg_t>
	class WriteonlyRegister : protected Register<ID, reg_t>
	{
	public:
		using data_t = reg_t;
		using reg_id = ID;

		__attribute__((always_inline)) inline WriteonlyRegister(volatile reg_t& reg) noexcept :
			Register<ID, reg_t>(reg) {}
			
		using Register<ID, reg_t>::write;
		using Register<ID, reg_t>::mergeWrite;
	};
	
	// __________________________________________________________________________________
	// Class "StrictWriteonlyRegister" wraps a single register which can only be written.
	// This Version does not use Read-Modify-Write Operations, a Merge-Write needs to be
	// initializes with the complete register value. (Defaults to resetValue)
	template<typename ID, std::integral reg_t, reg_t ResetValue = 0x00>
	class StrictWriteonlyRegister : protected Register<ID, reg_t>
	{
	protected:
		static constexpr reg_t resetValue = ResetValue;
	
	public:
		using data_t = reg_t;
		using reg_id = ID;

		__attribute__((always_inline)) inline StrictWriteonlyRegister(volatile reg_t& reg) noexcept :
			Register<ID, reg_t>(reg) {}
			
		using Register<ID, reg_t>::write;
		
		__attribute__((always_inline)) inline MergeWriter<ID, reg_t> mergeWrite(reg_t baseValue = ResetValue) noexcept
		{
			return MergeWriter<ID, reg_t>(this->reg, baseValue);
		}
	};
	
	// ____________________________________________________________________________________
	// Class "IgnorantWriteRegister" wraps a single register which can be read and written,
	// but a mergeWrite disregards any values currently present in the register. This safes
	// an additional read-operation and may be used for InterruptFlag-registers for example.
	// Use with caution!
	template<typename ID, std::integral reg_t, reg_t ResetValue = 0x00>
	class IgnorantWriteRegister : protected StrictWriteonlyRegister<ID, reg_t, ResetValue>
	{
	public:
		using data_t = reg_t;
		using reg_id = ID;
		
		__attribute__((always_inline)) inline IgnorantWriteRegister(volatile reg_t& reg) noexcept :
			StrictWriteonlyRegister<ID, reg_t, ResetValue>(reg) {}
			
		using Register<ID, reg_t>::read;
		using Register<ID, reg_t>::write;
		using StrictWriteonlyRegister<ID, reg_t, ResetValue>::mergeWrite;
	};
	
	
	// FIELDS

	// __________________________________________________________________________________________
	// Class "Field" wraps a single field within a register, implementing read- & write-functions
	template<typename RegID, std::integral reg_t, uint8_t Width, typename field_t = AutoFieldType<Width>>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && Width > 0 && Width <= 8 * sizeof(reg_t)
			 && sizeof(AutoFieldType<Width>) == sizeof(field_t)) class Field
	{
	protected:
		volatile reg_t& reg;

	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		const reg_t mask;
		const uint8_t offset;			

		__attribute__((always_inline)) inline Field(volatile reg_t& reg, uint8_t offset) noexcept :
			reg(reg), mask(((reg_t(1) << Width) -1) << offset), offset(offset) {}

		__attribute__((always_inline)) inline field_t read() const noexcept
		{
			return field_t((this->reg & mask) >> offset);
		}
		
		__attribute__((always_inline)) inline void write(field_t value) noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				this->reg = (this->reg & ~mask) | reg_t(std::to_underlying(value)) << offset;
			}
			else
			{
				this->reg = (this->reg & ~mask) | reg_t(value) << offset;
			}	
		}
	};
	
	// ___________________________________________________________________________________
	// Class "ReadonlyField" wraps a single field within a register which can only be read
	template<typename RegID, std::integral reg_t, uint8_t Width, typename field_t = AutoFieldType<Width>>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && Width > 0 && Width <= 8 * sizeof(reg_t)
			 && sizeof(AutoFieldType<Width>) == sizeof(field_t)) class ReadonlyField
	{
	protected:
		const volatile reg_t& reg;

	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		const reg_t mask;
		const uint8_t offset;			

		__attribute__((always_inline)) inline ReadonlyField(const volatile reg_t& reg, uint8_t offset) noexcept :
			reg(reg), mask(((reg_t(1) << Width) -1) << offset), offset(offset) {}

		__attribute__((always_inline)) inline field_t read() const noexcept
		{
			return field_t((this->reg & mask) >> offset);
		}
	};
	
	// _______________________________________________________________________________________
	// Class "WriteonlyField" wraps a single field within a register which can only be written
	template<typename RegID, std::integral reg_t, uint8_t Width, typename field_t = AutoFieldType<Width>>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && Width > 0 && Width <= 8 * sizeof(reg_t)
			 && sizeof(AutoFieldType<Width>) == sizeof(field_t))
	class WriteonlyField : protected Field<RegID, reg_t, Width, field_t>
	{
	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		using Field<RegID, reg_t, Width, field_t>::mask;
		using Field<RegID, reg_t, Width, field_t>::offset;

		__attribute__((always_inline)) inline WriteonlyField(volatile reg_t& reg, uint8_t offset) noexcept :
			Field<RegID, reg_t, Width, field_t>(reg, offset) {}
		
		using Field<RegID, reg_t, Width, field_t>::write;
	};
	
	// ______________________________________________________________________________________________
	// Class "StrictWriteonlyField" wraps a single field within a register which can only be written.
	// This implementation doesn't use read-modify-write, the full register value must be specified
	// for each write operation. (defaults to registerResetValue)
	template<typename RegID, std::integral reg_t, reg_t RegisterResetValue, uint8_t Width, typename field_t = AutoFieldType<Width>>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && Width > 0 && Width <= 8 * sizeof(reg_t)
			 && sizeof(AutoFieldType<Width>) == sizeof(field_t))
	class StrictWriteonlyField : protected Field<RegID, reg_t, Width, field_t>
	{
	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		using Field<RegID, reg_t, Width, field_t>::mask;
		using Field<RegID, reg_t, Width, field_t>::offset;		

		__attribute__((always_inline)) inline StrictWriteonlyField(volatile reg_t& reg, uint8_t offset) noexcept :
			Field<RegID, reg_t, Width, field_t>(reg, offset) {}
		
		__attribute__((always_inline)) inline void write(field_t value, reg_t registerValue = RegisterResetValue) noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				this->reg = (registerValue & ~mask) | reg_t(std::to_underlying(value)) << offset;
			}
			else
			{
				this->reg = (registerValue & ~mask) | reg_t(value) << offset;
			}	
		}
	};
	
	// ________________________________________________________________________________________________
	// Class "IgnorantWriteField" wraps a single field within a register which can be read and written,
	// but a write operation disregards all other values currently present in the register. This safes
	// an additional read-operation. A base value for the register may be submitted as second parameter
	// of any write-operation, otherwise it defaults to using the register's ResetValue. Use with caution!
	template<typename RegID, std::integral reg_t, reg_t RegisterResetValue, uint8_t Width, typename field_t = AutoFieldType<Width>>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && Width > 0 && Width <= 8 * sizeof(reg_t)
			 && sizeof(AutoFieldType<Width>) == sizeof(field_t))
	class IgnorantWriteField : protected StrictWriteonlyField<RegID, reg_t, RegisterResetValue, Width, field_t>
	{
	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		using Field<RegID, reg_t, Width, field_t>::mask;
		using Field<RegID, reg_t, Width, field_t>::offset;		

		__attribute__((always_inline)) inline IgnorantWriteField(volatile reg_t& reg, uint8_t offset) noexcept :
			StrictWriteonlyField<RegID, reg_t, RegisterResetValue, Width, field_t>(reg, offset) {}
		
		using Field<RegID, reg_t, Width, field_t>::read;
		using StrictWriteonlyField<RegID, reg_t, RegisterResetValue, Width, field_t>::write;
	};
	
	// _____________________________________________________________________________________________________
	// Class "SpreadField" wraps a single field within a register which is spread out over multiple sections,
	// implementing read- & write-functions
	template<typename RegID, std::integral reg_t, typename field_t, typename ... Sections>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && sizeof(reg_t) >= sizeof(field_t))
	class SpreadField
	{
	protected:
		volatile reg_t& reg;
		
	public:
		using data_t = field_t;
		using reg_id = RegID;
		using sections = SectionList<reg_t, Sections...>;
		
		const reg_t mask;

		__attribute__((always_inline)) inline SpreadField(volatile reg_t& reg) noexcept :
			reg(reg), mask(sections::getMask()) {}

		__attribute__((always_inline)) inline field_t read() const noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				return field_t(sections::template recombineValue<typename std::underlying_type<field_t>::type>(this->reg));
			}
			else
			{
				return sections::template recombineValue<field_t>(this->reg);
			}
		}
		
		__attribute__((always_inline)) inline void write(field_t value) noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				auto raw_value = std::to_underlying(value);
				this->reg = (this->reg & ~mask) | sections::spreadValue(raw_value);
			}
			else
			{
				this->reg = (this->reg & ~mask) | sections::spreadValue(value);
			}	
		}
	};
	
	// _____________________________________________________________________________________________________
	// Class "SpreadField" wraps a single field within a register which is spread out over multiple sections,
	// which can only be read.
	template<typename RegID, std::integral reg_t, typename field_t, typename ... Sections>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && sizeof(reg_t) >= sizeof(field_t))
	class ReadonlySpreadField
	{
	protected:
		const volatile reg_t& reg;
		
	public:
		using data_t = field_t;
		using reg_id = RegID;
		using sections = SectionList<reg_t, Sections...>;
		
		const reg_t mask;

		__attribute__((always_inline)) inline ReadonlySpreadField(volatile reg_t& reg) noexcept :
			reg(reg), mask(sections::getMask()) {}

		__attribute__((always_inline)) inline field_t read() const noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				return field_t(sections::template recombineValue<typename std::underlying_type<field_t>::type>(this->reg));
			}
			else
			{
				return sections::template recombineValue<field_t>(this->reg);
			}
		}
	};
	
	// _____________________________________________________________________________________________________
	// Class "WriteonlySpreadField" wraps a single field within a register which is spread out over multiple
	// sections, which can only be written.
	template<typename RegID, std::integral reg_t, typename field_t, typename ... Sections>
	requires((std::integral<field_t> || std::is_enum_v<field_t>) && sizeof(reg_t) >= sizeof(field_t))
	class WriteonlySpreadField : protected SpreadField<RegID, reg_t, field_t, Sections...>
	{		
	public:
		using data_t = field_t;
		using reg_id = RegID;
		using sections = SectionList<reg_t, Sections...>;
		
		using SpreadField<RegID, reg_t, field_t, Sections...>::mask;

		__attribute__((always_inline)) inline WriteonlySpreadField(volatile reg_t& reg) noexcept :
			SpreadField<RegID, reg_t, field_t, Sections...>(reg) {}
		
		using SpreadField<RegID, reg_t, field_t, Sections...>::write;
	};
	
	
	// FLAGS
	
	// ______________________________________________________________________________________________________
	// Class "Flag" wraps a Bit of a Register (as a bool or enum value), implementing read- & write-functions
	template<typename RegID, std::integral reg_t, typename field_t = bool>
	requires (std::same_as<field_t, bool> || (std::is_enum_v<field_t> && std::same_as<std::underlying_type_t<field_t>, bool>))
	class Flag
	{
	protected:
		volatile reg_t& reg;

	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		const reg_t mask;
		const uint8_t offset;			

		__attribute__((always_inline)) inline Flag(volatile reg_t& reg, uint8_t offset) noexcept :
			reg(reg), mask(1 << offset), offset(offset) {}

		__attribute__((always_inline)) inline field_t read() const noexcept
		{
			return field_t(bool(this->reg & mask));
		}
		
		__attribute__((always_inline)) inline void write(field_t value) noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				if (std::to_underlying(value))
				{
					this->reg |= mask;
				}
				else
				{
					this->reg &= ~mask;
				}
			}
			else
			{
				if (value)
				{
					this->reg |= mask;
				}
				else
				{
					this->reg &= ~mask;
				}
			}	
		}
		
		__attribute__((always_inline)) inline void set() noexcept
		{
			this->reg |= mask;
		}
		
		__attribute__((always_inline)) inline void clear() noexcept
		{
			this->reg &= ~mask;
		}
		
		__attribute__((always_inline)) inline void toggle() noexcept
		{
			this->reg ^= mask;
		}
		
		__attribute__((always_inline)) inline bool isSet() const noexcept
		{
			return bool(this->reg & mask);
		}
	};
	
	// ________________________________________________________________________________________________
	// Class "ReadonlyFlag" wraps a Bit of a Register (as a bool or enum value), which can only be read
	template<typename RegID, std::integral reg_t, typename field_t = bool>
	requires (std::same_as<field_t, bool> || (std::is_enum_v<field_t> && std::same_as<std::underlying_type_t<field_t>, bool>))
	class ReadonlyFlag
	{
	protected:
		const volatile reg_t& reg;

	public:
		using data_t = field_t;
		using reg_id = RegID;
		
		const reg_t mask;
		const uint8_t offset;			

		__attribute__((always_inline)) inline ReadonlyFlag(const volatile reg_t& reg, uint8_t offset) noexcept :
			reg(reg), mask(1 << offset), offset(offset) {}

		__attribute__((always_inline)) inline field_t read() const noexcept
		{
			return field_t(bool(this->reg & mask));
		}
		
		__attribute__((always_inline)) inline bool isSet() const noexcept
		{
			return bool(this->reg & mask);
		}
	};
	
	// ____________________________________________________________________________________________________
	// Class "WriteonlyFlag" wraps a Bit of a Register (as a bool or enum value), which can only be written
	template<typename RegID, std::integral reg_t, typename field_t = bool>
	requires (std::same_as<field_t, bool> || (std::is_enum_v<field_t> && std::same_as<std::underlying_type_t<field_t>, bool>))
	class WriteonlyFlag : protected Flag<RegID, reg_t, field_t>
	{
	public:
		using typename Flag<RegID, reg_t, field_t>::data_t;
		using typename Flag<RegID, reg_t, field_t>::reg_id;
		
		using Flag<RegID, reg_t, field_t>::mask;
		using Flag<RegID, reg_t, field_t>::offset;	

		__attribute__((always_inline)) inline WriteonlyFlag(volatile reg_t& reg, uint8_t offset) noexcept :
			Flag<RegID, reg_t, field_t>(reg, offset) {}
		
		using Flag<RegID, reg_t, field_t>::write;
		using Flag<RegID, reg_t, field_t>::set;
		using Flag<RegID, reg_t, field_t>::clear;
		using Flag<RegID, reg_t, field_t>::toggle;
	};
	
	// __________________________________________________________________________________________________________
	// Class "StrictWriteonlyFlag" wraps a Bit of a Register (as a bool or enum value), which can only be written
	// This implementation doesn't use read-modify-write, the full register value must be specified for each write-
	// operation. (defaults to registerResetValue)
	template<typename RegID, std::integral reg_t, reg_t RegisterResetValue, typename field_t = bool>
	requires (std::same_as<field_t, bool> || (std::is_enum_v<field_t> && std::same_as<std::underlying_type_t<field_t>, bool>))
	class StrictWriteonlyFlag : protected Flag<RegID, reg_t, field_t>
	{
	public:
		using typename Flag<RegID, reg_t, field_t>::data_t;
		using typename Flag<RegID, reg_t, field_t>::reg_id;
		
		using Flag<RegID, reg_t, field_t>::mask;
		using Flag<RegID, reg_t, field_t>::offset;		

		__attribute__((always_inline)) inline StrictWriteonlyFlag(volatile reg_t& reg, uint8_t offset) noexcept :
		Flag<RegID, reg_t, field_t>(reg, offset) {}
	
		__attribute__((always_inline)) inline void write(field_t value, reg_t registerValue = RegisterResetValue) noexcept
		{
			if constexpr (std::is_scoped_enum_v<field_t>)
			{
				if (std::to_underlying(value))
				{
					this->reg = registerValue | mask;
				}
				else
				{
					this->reg = registerValue & ~mask;
				}
			}
			else
			{
				if (value)
				{
					this->reg = registerValue | mask;
				}
				else
				{
					this->reg = registerValue & ~mask;
				}
			}	
		}
		
		__attribute__((always_inline)) inline void set(reg_t registerValue = RegisterResetValue) noexcept
		{
			this->reg = registerValue | mask;
		}
		
		__attribute__((always_inline)) inline void clear(reg_t registerValue = RegisterResetValue) noexcept
		{
			this->reg = registerValue & ~mask;
		}
	};
	
	// __________________________________________________________________________________________________________
	// Class "IgnorantWriteFlag" wraps a Bit of a Register (as a bool or enum value), it can be read and written,
	// but a write operation disregards all other values currently present in the register. This safes an
	// additional read-operation. A base value for the register may be submitted as second parameter of any write-
	// operation, otherwise it defaults to using the register's ResetValue. Use with caution!
	template<typename RegID, std::integral reg_t, reg_t RegisterResetValue, typename field_t = bool>
	requires (std::same_as<field_t, bool> || (std::is_enum_v<field_t> && std::same_as<std::underlying_type_t<field_t>, bool>))
	class IgnorantWriteFlag : protected StrictWriteonlyFlag<RegID, reg_t, RegisterResetValue, field_t>
	{
	public:
		using typename Flag<RegID, reg_t, field_t>::data_t;
		using typename Flag<RegID, reg_t, field_t>::reg_id;
		
		using Flag<RegID, reg_t, field_t>::mask;
		using Flag<RegID, reg_t, field_t>::offset;			

		__attribute__((always_inline)) inline IgnorantWriteFlag(volatile reg_t& reg, uint8_t offset) noexcept :
		StrictWriteonlyFlag<RegID, reg_t, RegisterResetValue, field_t>(reg, offset) {}
	
		using Flag<RegID, reg_t, field_t>::read;
		using StrictWriteonlyFlag<RegID, reg_t, RegisterResetValue, field_t>::write;			
		using StrictWriteonlyFlag<RegID, reg_t, RegisterResetValue, field_t>::set;
		using StrictWriteonlyFlag<RegID, reg_t, RegisterResetValue, field_t>::clear;
		using Flag<RegID, reg_t, field_t>::toggle;
		using Flag<RegID, reg_t, field_t>::isSet;
	};
}
