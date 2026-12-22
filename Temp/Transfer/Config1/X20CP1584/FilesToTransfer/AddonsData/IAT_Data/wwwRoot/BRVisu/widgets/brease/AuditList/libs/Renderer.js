define([
    'widgets/brease/TableWidget/libs/Renderer', 
    'brease/events/BreaseEvent'
], function (SuperClass, BreaseEvent) {
    
    'use strict';
    /** 
     * @class widgets.brease.AuditList.libs.Renderer
     * Class for rendering the widget.
     */
    
    var RendererClass = SuperClass.extend(function Renderer(widget) {
            SuperClass.call(this);
            this.widget = widget;
        }, null),
    
        p = RendererClass.prototype;

    /**
     * @method _colorMeBlue
     * @private
     * Colloquialism: color me blue - make me feel sad. Used in Blues music.
     * This method will iterate over the currently displayed data set in the data table and if a row fits the criteria selected in the styling dialog,
     * it will be given the style class that corresponds to this rule.
     */
    p._colorMeBlue = function () {
    
        if (this.widget.model.currentData === undefined || !this.dt.exists()) { return; }
        if (this.widget.model.currentData.length === 0) { return; }
                
        for (var j = 0; j < this.widget.el.find('tbody').children().length; j += 1) {
            for (var i = 0; i < this.widget.settings.config.style.length; i += 1) {
    
                var offset = (this.dt.getFilteredPage() * this.widget.settings.itemsPerPage) + j,
                    currRow = this.dt.getFilteredOffset(offset);
                if (currRow === undefined) {
                    continue;
                }
                var currTyp = this.widget.model.currentData[currRow].typ,
                    rowEligible = this._rowEligibility(currTyp, this.widget.settings.config.style[i]);
    
                if (rowEligible) {
                    this.widget.el.find('tbody').children('tr:eq(' + j + ')').addClass('widgets_brease_AuditListStyle_style_style' + this.widget.settings.config.style[i].namePos);
                }
            }
        }
    };

    /**
     * @method _rowEligibility
     * Helper method for the _colorMeBlue function
     * @private
     * @param {Integer} currState
     * @param {Integer} currSev
     * @param {Object} style
     * @param {Integer} style.statePos
     * @param {Boolean} style.sevOneUse
     * @param {Integer} style.sevOne
     * @param {Integer} style.sevOnePos
     * @param {Boolean} style.sevTwoUse
     * @param {Integer} style.sevTwo
     * @param {Integer} style.sevTwoPos
     * @param {Integer} style.sevTwo
     * @returns {Boolean} 
     */
    p._rowEligibility = function (currState, style) {
        //First check state (act, act ack, inact)
        if (currState === style.statePos) {
            return true;
        } else {
            return false;
        }
    };
    
    /**
     * @method _pageChange
     * Method to change the page via the actions specified in the widget class. It will 
     * get the currently displayed page, the last page that is part of the datatables, 
     * and finally it will forward this information to the controller.
     */
    p._pageChange = function () {
        if (this.dt.exists()) {
            var curr = this._getDataTablePageInfo().page + 1;
            var last = this.widget.controller.getTotalNumberOfPages();
            this.widget.controller._pageChange(curr, last);
        }
    };

    /**
     * @method 
     * @private
     * This method will update the total number of pages that are available to the
     * widget from the backend. If the number of pagination buttons are more than two
     * (Previous and Next) and there is no ellipsis available already; an ellipsis and
     * a last button (to navigate to load more data) will be added. If an ellipsis is
     * available the last button will just updated with the last available page from the
     * backend.
     */
    p._updateLastbutton = function () {
        if (this.internal.searchInProgress || this.widget.settings.filterConfiguration.length > 0) return;

        var nbrOfPages = this.widget.controller.getTotalNumberOfPages();
        if (this.widget.el.find('.paginate_button').length > 2) {
            if (this.widget.el.find('.ellipsis').length === 0 && this._getDataTablePageInfo().pages < nbrOfPages) {
                this._addEllipsis(nbrOfPages);
            } else {
                this.widget.el.find('.paginate_button:eq(-2)').text(nbrOfPages);
            }
        }
    };
    /**
     * @method 
     * @private
     * This method will add an ellipsis and a "navigation" pagination button to the pagination
     * buttons so more data can be retrieved. The eventhandler "one" is used so that jquery
     * removes it again as soon as it has been called.
     * @param {Integer} nbrOfPages the total number of pages available in the backend
     */
    p._addEllipsis = function (nbrOfPages) {
        $('<span class="ellipsis">...</span><a class="paginate_button widgets_brease_ToggleButton_style_default breaseButton"><span>' + nbrOfPages + '</span></a>')
            .on(BreaseEvent.CLICK, this._bind(this.widget.controller._scrolledToBottom))
            .insertBefore(this.widget.el.find('.paginate_button:last'));
    };
    
    return RendererClass;
});
