#pragma once

#include <cstdint>
#include "mmio.hpp"


namespace mycel::mmio::vrefbuf_g0
{
	//System configuration controller 
	class Vrefbuf
	{
		Vrefbuf() = delete;
		~Vrefbuf() = delete;
		Vrefbuf(Vrefbuf const&) = delete;
		void operator=(Vrefbuf const&) = delete;

	public:

		// MMIO:
		class Mmio
		{
			Mmio() = delete;
			[[maybe_unused]] const uint8_t reserved0x0to0x2F[48];
		public:
			volatile uint32_t vrefbuf_csr;
			volatile uint32_t vrefbuf_ccr;
		} mmio;


		// REGISTERS:

		//VREFBUF control and status register 
		inline auto vrefbuf_csr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.vrefbuf_csr);
		}


		//VREFBUF calibration control register 
		inline auto vrefbuf_ccr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34;
			return Register<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.vrefbuf_ccr);
		}


		// ENUMS:

		enum class Vrs : bool
		{
			VrefOut1_2048mV = false,
			VrefOut2_2500mV = true
		};


		// FIELDS & FLAGS:

		//Voltage reference buffer mode enable This bit is used to enable the voltage reference buffer mode. 
		inline auto envr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.vrefbuf_csr, 0);
		}

		//High impedance mode This bit controls the analog switch to connect or not the VREF+ pin. Refer to 
		//Table196: VREF buffer modes for the mode descriptions depending on ENVR bit configuration. 
		inline auto hiz() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.vrefbuf_csr, 1);
		}

		//Voltage reference buffer ready 
		inline auto vrr() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return ReadonlyFlag<RegisterID<AdrOffset, Mmio>, uint32_t>(this->mmio.vrefbuf_csr, 3);
		}

		//Voltage reference scale. 0: Voltage reference set to VREF_OUT1 (around 2.048 V). 1: Voltage 
		//reference set to VREF_OUT2 (around 2.5 V). 
		inline auto vrs() noexcept
		{
			constexpr unsigned int AdrOffset = 0x30;
			return Flag<RegisterID<AdrOffset, Mmio>, uint32_t, Vrs>(this->mmio.vrefbuf_csr, 2);
		}

		//Trimming code These bits are automatically initialized after reset with the trimming value stored 
		//in the Flash memory during the production test. Writing into these bits allows to tune the internal 
		//reference buffer voltage. 
		inline auto trim() noexcept
		{
			constexpr unsigned int AdrOffset = 0x34;
			return Field<RegisterID<AdrOffset, Mmio>, uint32_t, 6>(this->mmio.vrefbuf_ccr, 0);
		}

	};

} // mycel::mmio
