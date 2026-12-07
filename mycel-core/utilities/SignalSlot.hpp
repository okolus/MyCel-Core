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

#include "meta.hpp"
#include <type_traits>
#include <utility>


namespace mycel
{
	namespace signalSlotHelper
	{
		template<auto F, typename... Args>
		concept SlotFunction = requires { requires std::is_nothrow_invocable<decltype(F), Args...>::value; };
		template<auto Method, class Base, class Type, typename... Args>
		concept SlotMethod = requires {
			requires std::is_nothrow_invocable<decltype(Method), Type, Args...>::value;
			requires std::is_base_of<Base, Type>::value;
		};

		template<typename... Args> class SlotBase; //!< Forward declaration for friend
	
		/**
		 * Base class to create a Signal with variable argument list
		 *
		 * Not meant to instance it directly. Use "Signal" or "SimpleSignal" instead!
		 */
		template<class T, typename... Args> class SignalBase
		{
			friend class SlotBase<Args...>; //!< friend to call private methods (set-/removeSlot)
			T* slot = nullptr;				//!< Pointer to the first connected Slot
	
		public:
	
			/**
			 * Executes the Signal and calls all connected Slots
			 *
			 * @param args Variable argument list
			 */
			inline bool trigger(Args... args) const noexcept
			{
				if (slot != nullptr)
				{
					slot->trigger(std::forward<Args>(args)...);
					return true;
				}
				return false;
			}
	
		private:
			/**
			 * Connects a Slot to the Signal
			 *
			 * Not meant to be used directly. Use "connectSignal"-Method of the Slot instead!
			 *
			 * @param slot Pointer to the Slot to connect
			 */
			void setSlot(T* slot) noexcept
			{
	
				T** tmpSlot = &this->slot;
				while (*tmpSlot != nullptr)
				{
					tmpSlot = &((*tmpSlot)->nextSlot);
				}
				*tmpSlot = slot;
			}
	
			/**
			 * Disconnects a Slot from the Signal
			 *
			 * Not meant to be used directly. Use "disconnectSignal"-Method of the Slot instead!
			 *
			 * @param slot Pointer to the Slot to disconnect
			 */
			bool removeSlot(T* slot) noexcept
			{
				T** tmpSlot = &this->slot;
				T** prevSlot = nullptr;
				while (*tmpSlot != nullptr)
				{
					if (*tmpSlot == slot)
					{
						if (prevSlot == nullptr)
						{
							this->slot = (*tmpSlot)->nextSlot;
						}
						else
						{
							(*prevSlot)->nextSlot = (*tmpSlot)->nextSlot;
						}
						return true;
					}
					prevSlot = tmpSlot;
					tmpSlot = &((*tmpSlot)->nextSlot);
				}
				return false;
			}
			
			// Prevent Copying of any kind
			SignalBase(const SignalBase&) = delete;
			void operator=(const SignalBase&) = delete;
	
		protected:
			constexpr inline SignalBase() noexcept {};
			
			inline ~SignalBase() noexcept
			{
				while(slot != nullptr)
				{
					slot->disconnectSignal();
				}
			}
		};
	
		/**
		 * Base class to create a Slot with variable argument list
		 *
		 * Not meant to instance it directly. Use "Slot" or "SimpleSlot" instead!
		 */
		template<typename... Args> class SlotBase
		{
		private:
			friend class SignalBase<SlotBase<Args...>, Args...>; //!< friend to call private methods (trigger)
			SlotBase<Args...>* nextSlot = nullptr;				 //!< Pointer to the next slot
			SignalBase<SlotBase<Args...>, Args...>* signal = nullptr;
	
			///Structure to hold the data needed to invoke a handler
			struct Delegate final
			{
				//Contexpr Contructor
				constexpr inline Delegate() : obj(nullptr), invoker(nullptr) {}
	
				///The object upon to invoke registered class-methods respectively the argument with which to call registered functions.
				void* obj = nullptr;
	
				///The pointer to the functions which wraps the actual handler invocation.
				void (*invoker)(void* obj, Args...) noexcept;
			} target;
	
			///Wrapper to invoke class-methods
			template<class T, void (T::*method)(Args... args)>
			static inline void invokeMethod(void* obj, Args... args) noexcept
			{
				T* t = static_cast<T*>(obj);
				(t->*method)(std::forward<Args>(args)...);
			}
	
			///Wrapper to invoke function without obj.
			template<void (*function)(Args... args)> static inline void invokeFunction(void* obj, Args... args) noexcept
			{
				function(std::forward<Args>(args)...);
			}
	
			/**
			 * Execute this slot and call the trigger of the next one.
			 *
			 * Not meant to be called directly. Use "trigger"-method of the Signal instead!
			 *
			 * @param args Variable argument list
			 */
			inline void trigger(Args&&... args) noexcept
			{
				target.invoker(target.obj, args...);
				if (this->nextSlot != nullptr)
				{
					this->nextSlot->trigger(std::forward<Args>(args)...);
				}
			}
			
			// Prevent Copying of any kind
			SlotBase(const SlotBase&) = delete;
			void operator=(const SlotBase&) = delete;
	
		public:
			/**
			 * Connect the Slot to a Signal
			 *
			 * Only one Signal can be connected to each Slot!
			 *
			 * @param signal Signal with correct arguments
			 */
			inline void connectSignal(SignalBase<SlotBase<Args...>, Args...>* signal) noexcept
			{
				if (this->signal != nullptr)
				{
					this->disconnectSignal();
				}
				signal->setSlot(this);
				this->signal = signal;
			}
	
	
			/**
			 * Disconnects the Slot from the currently connected Signal
			 */
			inline void disconnectSignal() noexcept
			{
				if (this->signal != nullptr)
				{
					this->signal->removeSlot(this);
					this->signal = nullptr;
				}
			}
	
	
			inline ~SlotBase() noexcept { this->disconnectSignal(); }
	
		protected:
			/**
			 * Helper to get a function in the constructor
			 */
			template<void (*function)(Args...)> struct Function
			{
				void (*fnData)(Args...) = function;
			};
	
			/**
			 * Helper to get a method in the constructor
			 */
			template<class T, void (T::*method)(Args...)> struct Method
			{
				using cData = T;
				void (T::*mData)(Args...) = method;
			};
	
			template<void function(Args...)> constexpr SlotBase(SlotBase<Args...>::Function<function>) noexcept
			{
				this->target.invoker = &invokeFunction<function>;
			}
	
			template<class T, void (T::*method)(Args...)>
			constexpr SlotBase(SlotBase<Args...>::Method<T, method>, T& object) noexcept
			{
				this->target.invoker = &invokeMethod<T, method>;
				this->target.obj = &object;
			}
	
			template<void function(Args...)>
			constexpr SlotBase(
				SlotBase<Args...>::Function<function>, SignalBase<SlotBase<Args...>, Args...>* signal) noexcept :
				signal(signal)
			{
				this->target.invoker = &invokeFunction<function>;
				this->signal = signal;
				signal->setSlot(this);
			}
	
			template<class T, void (T::*method)(Args...)>
			constexpr SlotBase(
				SlotBase<Args...>::Method<T, method>, T& object, SignalBase<SlotBase<Args...>, Args...>* signal) noexcept :
				signal(signal)
			{		
				this->target.invoker = &invokeMethod<T, method>;
				this->signal = signal;
				this->target.obj = &object;
				signal->setSlot(this);
			}
		};
	
	}
	
	/**
	 * Class to create Signal-instances with variable arguments
	 *
	 * @param Args Variable argument list
	 * @example
	 * void function_code(int) noexcept{...}
	 * class MyClass{public: void method_code(int val) noexcept{...}};
	 * MyClass myInstance;
	 *
	 * //Creating a Signal with int parameter
	 * Signal<int> intSignal;
	 *
	 * //Creating Slots and connecting them directly to the Signal
	 * Slot<function_code, int> functionSlot1(&intSignal);
	 * Slot<&MyClass::method_code, int> methodSlot1(myInstance, &intSignal);
	 *
	 * //Creating Slots and connecting them later
	 * Slot<function_code, int> functionSlot2();
	 * Slot<&MyClass::method_code, int> methodSlot2(myInstance);
	 * ...
	 * functionSlot2.connectSignal(&intSignal);
	 * methodSlot2.connectSignal(&intSignal);
	 *
	 * //Calling all connected Slots by triggering the signal
	 * intSignal.trigger(5);
	 *
	 */
	template<typename... Args> class Signal : public signalSlotHelper::SignalBase<signalSlotHelper::SlotBase<Args...>, Args...>
	{
	public:
		constexpr Signal() noexcept : signalSlotHelper::SignalBase<signalSlotHelper::SlotBase<Args...>, Args...>() {};
		
		// Prevent Copying of any kind
		Signal(const Signal&) = delete;
		void operator=(const Signal&) = delete;
	};

	/**
	 * Class to create Slot-instances with variable arguments
	 *
	 * @param CALLABLE reference to Function or Method to be called
	 * @param Args Variable argument list
	 */
	template<auto CALLABLE, typename... Args> class Slot : public signalSlotHelper::SlotBase<Args...>
	{
	public:

		/**
		 * Creates an instance for a function without connecting it directly to a signal
		 */
		 
		constexpr Slot() noexcept requires signalSlotHelper::SlotFunction<CALLABLE, Args...> :
			signalSlotHelper::SlotBase<Args...>(typename signalSlotHelper::SlotBase<Args...>::template Function<CALLABLE>())
		{
		}
		
		// Prevent Copying of any kind
		Slot(const Slot&) = delete;
		void operator=(const Slot&) = delete;

		/**
		 * Creates an instance for a method without connecting it directly to a signal
		 *
		 * @param object instance to call the method on
		 */
		template<class T>
		requires signalSlotHelper::SlotMethod<CALLABLE, typename meta::class_from_member_fn<decltype(CALLABLE)>::type, T, Args...>
		constexpr Slot(T& object) noexcept :
			signalSlotHelper::SlotBase<Args...>(typename signalSlotHelper::SlotBase<Args...>::template Method<
								  typename meta::class_from_member_fn<decltype(CALLABLE)>::type, CALLABLE>(),
				static_cast<meta::class_from_member_fn<decltype(CALLABLE)>::type&>(object))
		{
		}

		/**
		 * Creates an instance for a function and connects it directly to a signal
		 *
		 * @param signal connect the new slot directly with this signal
		 */
		constexpr Slot(Signal<Args...>* signal) noexcept requires signalSlotHelper::SlotFunction<CALLABLE, Args...> :
			signalSlotHelper::SlotBase<Args...>(typename signalSlotHelper::SlotBase<Args...>::template Function<CALLABLE>(), signal)
		{
		}

		/**
		 * Creates an instance for a method and connects it directly to a signal
		 *
		 * @param object instance to call the method on
		 * @param signal connect the new slot directly with this signal
		 */
		template<class T>
		requires signalSlotHelper::SlotMethod<CALLABLE, typename meta::class_from_member_fn<decltype(CALLABLE)>::type, T, Args...>
		constexpr Slot(T& object, Signal<Args...>* signal) noexcept :
			signalSlotHelper::SlotBase<Args...>(typename signalSlotHelper::SlotBase<Args...>::template Method<
								  typename meta::class_from_member_fn<decltype(CALLABLE)>::type, CALLABLE>(),
				static_cast<meta::class_from_member_fn<decltype(CALLABLE)>::type&>(object), signal)
		{
		}
	};

	/**
	 * Signal without parameters
	 */
	using SimpleSignal = Signal<>;

	/**
	 * Slot without parameters
	 */
	template<auto CALLABLE> using SimpleSlot = Slot<CALLABLE>;


} //namespace mycel
