#pragma once

// The one supported configuration. Code in users/ and in the keymap relies on it and has no guards of its own.

#ifndef COMMUNITY_MODULE_AUTOCORRECT_ENABLE
#    error "AUTOCORRECT module is required"
#endif

#ifndef COMMUNITY_MODULE_CHAT_MODE_ENABLE
#    error "CHAT_MODE module is required"
#endif

#ifndef COMMUNITY_MODULE_DROPSHIFT_ENABLE
#    error "DROPSHIFT module is required"
#endif

#ifndef COMMUNITY_MODULE_HELP_ENABLE
#    error "HELP module is required"
#endif

#ifndef COMMUNITY_MODULE_LED_STATE_MACHINE_ENABLE
#    error "LED_STATE_MACHINE module is required"
#endif

#ifndef COMMUNITY_MODULE_MACRO_FEEDBACK_ENABLE
#    error "MACRO_FEEDBACK module is required"
#endif

#ifndef COMMUNITY_MODULE_PL_TILDE_ENABLE
#    error "PL_TILDE module is required"
#endif

#ifndef COMMUNITY_MODULE_RGB_STATE_MACHINE_ENABLE
#    error "RGB_STATE_MACHINE module is required"
#endif

#ifndef COMMUNITY_MODULE_SECRETS_ENABLE
#    error "SECRETS module is required"
#endif

#ifndef CAPS_WORD_ENABLE
#    error "CAPS_WORD feature is required"
#endif

#ifndef COMBO_ENABLE
#    error "COMBO feature is required"
#endif

#ifndef DEFERRED_EXEC_ENABLE
#    error "DEFERRED_EXEC feature is required"
#endif

#ifndef DYNAMIC_MACRO_ENABLE
#    error "DYNAMIC_MACRO feature is required"
#endif
